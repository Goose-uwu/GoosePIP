#include "pip_renderer.hpp"

// пасхалка от ии

static constexpr int PORTAL_TURN_MS = 480;
static constexpr int PORTAL_DROP_MS = 1040;
static constexpr int PORTAL_RETURN_MS = 4950;
static constexpr int PORTAL_HOME_MS = 5330;
static constexpr int PORTAL_DURATION_MS = 5650;

static constexpr int PORTAL_EXIT_Y_PX = 80;
static constexpr int PORTAL_ENTRY_Y_PX = 160;
static constexpr int PORTAL_GAP_PX = PORTAL_ENTRY_Y_PX - PORTAL_EXIT_Y_PX;
static constexpr int PORTAL_RELEASE_PX = 19;
static constexpr double PORTAL_INITIAL_SPEED = 26.0;
static constexpr double PORTAL_GRAVITY = 142.0;
static constexpr int PORTAL_MAX_SPEED = 365;
static constexpr int PORTAL_MAX_SPEED_HOLD_MS = 700;
static constexpr double PORTAL_ACCELERATION_S = (PORTAL_MAX_SPEED - PORTAL_INITIAL_SPEED) / PORTAL_GRAVITY;
static constexpr double PORTAL_DISTANCE_AT_MAX_PX =
    PORTAL_RELEASE_PX + (PORTAL_INITIAL_SPEED + PORTAL_MAX_SPEED) / 2 * PORTAL_ACCELERATION_S;

// Промах происходит при следующем попадании после паузы на максимальной скорости.
static constexpr int PORTAL_MISS_PASS = static_cast<int>(
    (PORTAL_DISTANCE_AT_MAX_PX + PORTAL_MAX_SPEED * PORTAL_MAX_SPEED_HOLD_MS / 1000.0) / PORTAL_GAP_PX);

static int portal_sway(int elapsed_ms) {
    constexpr int SWAY_PERIOD_MS = 980;
    constexpr int SWAY_WIDTH_PX = 17;
    int angle = elapsed_ms % SWAY_PERIOD_MS * 360 / SWAY_PERIOD_MS;
    return -SWAY_WIDTH_PX * lv_trigo_sin(angle) / LV_TRIGO_SIN_MAX;
}

static int portal_exit_x(int pass, int center_x) {
    if (pass <= 0) {
        return center_x;
    }

    // Время выхода наверху считаем из пройденного шариком пути.
    int distance = pass * PORTAL_GAP_PX;
    double exit_seconds;
    if (distance < PORTAL_DISTANCE_AT_MAX_PX) {
        double exit_speed = sqrt(PORTAL_INITIAL_SPEED * PORTAL_INITIAL_SPEED
                                 + 2 * PORTAL_GRAVITY * (distance - PORTAL_RELEASE_PX));
        exit_seconds = (exit_speed - PORTAL_INITIAL_SPEED) / PORTAL_GRAVITY;
    } else {
        exit_seconds = PORTAL_ACCELERATION_S + (distance - PORTAL_DISTANCE_AT_MAX_PX) / PORTAL_MAX_SPEED;
    }
    return center_x + portal_sway(static_cast<int>(exit_seconds * 1000));
}

uint32_t PipRenderer::play_portal() {
    // Используем тот же таймлайн. Сон или новый осмотр остановят пасхалку.
    lv_anim_timeline_delete(look_timeline);
    look_timeline = lv_anim_timeline_create();
    lv_anim_delete(this, blink_frame);
    left_eye.reset();
    right_eye.reset();

    portal_ball = lv_obj_create(face);
    lv_obj_remove_style_all(portal_ball);
    lv_obj_set_clickable(portal_ball, false);
    lv_obj_set_scrollable(portal_ball, false);
    lv_obj_set_style_bg_color(portal_ball, lv_color_white(), 0);
    lv_obj_set_style_radius(portal_ball, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_hidden(portal_ball, true);

    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, this);
    lv_anim_set_values(&anim, 0, PORTAL_DURATION_MS);
    lv_anim_set_duration(&anim, PORTAL_DURATION_MS);
    lv_anim_set_exec_cb(&anim, portal_frame);
    lv_anim_timeline_add(look_timeline, 0, &anim);
    lv_anim_timeline_start(look_timeline);

    // У таймлайна одна общая анимация. Убираем шарик и при завершении, и при отмене.
    if (auto *playback = lv_anim_get(look_timeline, nullptr)) {
        lv_anim_set_user_data(playback, this);
        lv_anim_set_completed_cb(playback, portal_finished);
        lv_anim_set_deleted_cb(playback, portal_cleanup);
    }

    return PORTAL_DURATION_MS + BLINK_CLOSE_MS + BLINK_CLOSED_MS + BLINK_OPEN_MS;
}

void PipRenderer::portal_frame(void *renderer, int32_t elapsed_ms) {
    auto *render = static_cast<PipRenderer *>(renderer);
    constexpr int LEFT_CENTER_X = LEFT_EYE_X_PX + EYE_WIDTH_PX / 2;
    constexpr int RIGHT_CENTER_X = RIGHT_EYE_X_PX + EYE_WIDTH_PX / 2;
    constexpr int CENTER_Y = EYE_Y_PX + EYE_HEIGHT_PX / 2;
    constexpr int PORTAL_CENTER_X = (LEFT_CENTER_X + RIGHT_CENTER_X) / 2;
    constexpr int UPPER_EYE_Y = PORTAL_EXIT_Y_PX - 10;
    constexpr int LOWER_EYE_Y = PORTAL_ENTRY_Y_PX + 10;

    // В конце оставляем расчёт падения в последней позе и возвращаем глаза домой.
    int game_ms = elapsed_ms < PORTAL_RETURN_MS ? elapsed_ms : PORTAL_RETURN_MS;
    int fall_ms = game_ms > PORTAL_DROP_MS ? game_ms - PORTAL_DROP_MS : 0;
    int upper_x = PORTAL_CENTER_X + portal_sway(fall_ms);
    int lower_x = PORTAL_CENTER_X;
    int ball_x = upper_x;
    int ball_y = lv_map(game_ms, PORTAL_TURN_MS, PORTAL_DROP_MS,
                        UPPER_EYE_Y, PORTAL_EXIT_Y_PX + PORTAL_RELEASE_PX);
    int ball_width = lv_map(game_ms, PORTAL_TURN_MS, PORTAL_DROP_MS, 1, 14);
    int ball_height = ball_width;
    int ball_opacity = lv_map(game_ms, PORTAL_TURN_MS, PORTAL_DROP_MS, 0, LV_OPA_COVER);

    if (game_ms >= PORTAL_DROP_MS) {
        // Попадание переносит шарик наверх. После разгона он ещё летит на предельной скорости.
        double seconds = fall_ms / 1000.0;
        double distance;
        int speed;
        if (seconds < PORTAL_ACCELERATION_S) {
            distance = PORTAL_RELEASE_PX + PORTAL_INITIAL_SPEED * seconds
                       + PORTAL_GRAVITY * seconds * seconds / 2;
            speed = static_cast<int>(PORTAL_INITIAL_SPEED + PORTAL_GRAVITY * seconds);
        } else {
            distance = PORTAL_DISTANCE_AT_MAX_PX + PORTAL_MAX_SPEED * (seconds - PORTAL_ACCELERATION_S);
            speed = PORTAL_MAX_SPEED;
        }
        int pass = static_cast<int>(distance / PORTAL_GAP_PX);
        if (pass > PORTAL_MISS_PASS) {
            pass = PORTAL_MISS_PASS;
        }
        int distance_in_pass = static_cast<int>(distance) - pass * PORTAL_GAP_PX;

        // Шарик падает на той боковой координате, где вышел из верхнего глаза.
        ball_x = portal_exit_x(pass, PORTAL_CENTER_X);

        ball_y = PORTAL_EXIT_Y_PX + distance_in_pass;
        ball_width = lv_map(speed, 140, PORTAL_MAX_SPEED, 14, 4);
        ball_height = lv_map(speed, 140, PORTAL_MAX_SPEED, 14, 36);
        ball_opacity = lv_map(distance_in_pass, 0, 10, 0, LV_OPA_COVER);

        lower_x = lv_map(distance_in_pass, 0, PORTAL_GAP_PX / 3, portal_exit_x(pass - 1, PORTAL_CENTER_X), ball_x);
        if (pass == PORTAL_MISS_PASS) {
            // Последний раз нижний глаз отъезжает слишком далеко. Шарик летит дальше вниз.
            lower_x += lv_map(distance_in_pass, 22, PORTAL_GAP_PX - 4, 0, 48);
        } else {
            // Нижний глаз гуляет то влево, то вправо и успевает подставиться под шарик.
            constexpr int LOWER_SWAY_PX = 18;
            int angle = lv_map(distance_in_pass, pass == 0 ? PORTAL_RELEASE_PX : 0, PORTAL_GAP_PX, 0, 180);
            int direction = pass % 2 == 0 ? 1 : -1;
            lower_x += direction * LOWER_SWAY_PX * lv_trigo_sin(angle) / LV_TRIGO_SIN_MAX;
            if (distance_in_pass > PORTAL_GAP_PX - 12) {
                ball_opacity = lv_map(distance_in_pass, PORTAL_GAP_PX - 12, PORTAL_GAP_PX, LV_OPA_COVER, 0);
            }
        }
    }

    if (elapsed_ms < PORTAL_TURN_MS) {
        int rotation = lv_map(elapsed_ms, 0, PORTAL_TURN_MS, 0, 90);
        render->left_eye.set_rotation(rotation);
        render->right_eye.set_rotation(rotation);
        render->left_eye.set_offset(lv_map(elapsed_ms, 0, PORTAL_TURN_MS, 0, PORTAL_CENTER_X - LEFT_CENTER_X),
                                    lv_map(elapsed_ms, 0, PORTAL_TURN_MS, 0, UPPER_EYE_Y - CENTER_Y));
        render->right_eye.set_offset(lv_map(elapsed_ms, 0, PORTAL_TURN_MS, 0, PORTAL_CENTER_X - RIGHT_CENTER_X),
                                     lv_map(elapsed_ms, 0, PORTAL_TURN_MS, 0, LOWER_EYE_Y - CENTER_Y));
    } else {
        int rotation = lv_map(elapsed_ms, PORTAL_RETURN_MS, PORTAL_HOME_MS, 90, 0);
        int follow_down = lv_map(elapsed_ms, PORTAL_HOME_MS + 120, PORTAL_DURATION_MS, 10, 0);
        render->left_eye.set_rotation(rotation);
        render->right_eye.set_rotation(rotation);
        render->left_eye.set_offset(lv_map(elapsed_ms, PORTAL_RETURN_MS, PORTAL_HOME_MS, upper_x - LEFT_CENTER_X, 0),
                                    lv_map(elapsed_ms, PORTAL_RETURN_MS, PORTAL_HOME_MS, UPPER_EYE_Y - CENTER_Y, follow_down));
        render->right_eye.set_offset(lv_map(elapsed_ms, PORTAL_RETURN_MS, PORTAL_HOME_MS, lower_x - RIGHT_CENTER_X, 0),
                                     lv_map(elapsed_ms, PORTAL_RETURN_MS, PORTAL_HOME_MS, LOWER_EYE_Y - CENTER_Y, follow_down));
    }

    if (elapsed_ms < PORTAL_TURN_MS || elapsed_ms >= PORTAL_RETURN_MS) {
        lv_obj_set_hidden(render->portal_ball, true);
        return;
    }
    lv_obj_set_size(render->portal_ball, ball_width, ball_height);
    lv_obj_set_pos(render->portal_ball, ball_x - ball_width / 2, ball_y - ball_height / 2);
    lv_obj_set_style_bg_opa(render->portal_ball, ball_opacity, 0);
    lv_obj_set_hidden(render->portal_ball, false);
}

void PipRenderer::portal_finished(lv_anim_t *anim) {
    auto *render = static_cast<PipRenderer *>(lv_anim_get_user_data(anim));
    render->blink();
}

void PipRenderer::portal_cleanup(lv_anim_t *anim) {
    auto *render = static_cast<PipRenderer *>(lv_anim_get_user_data(anim));
    lv_obj_delete(render->portal_ball);
    render->portal_ball = nullptr;
    render->left_eye.reset();
    render->right_eye.reset();
}
