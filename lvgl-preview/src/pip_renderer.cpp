#include "pip_renderer.hpp"

// Смещение от обычного положения до крайней точки осмотра.
static constexpr int LOOK_DISTANCE_PX = 10;

static void set_eye_x(void *eye, int32_t x){
    lv_obj_set_x(static_cast<lv_obj_t *>(eye), x);
    // lv_anim_t anim = lv_anim_init(&anim);
}

static void animate_eye_x(lv_obj_t *eye, int32_t target_x){
    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, eye);

    lv_anim_set_values(&anim, lv_obj_get_x(eye), lv_obj_get_x(eye) + target_x);
    lv_anim_set_duration(&anim,180);
    lv_anim_set_exec_cb(&anim, set_eye_x);

    // Первый задаёт паузу в крайней правой точке, второй — время обратного движения.
    lv_anim_set_reverse_delay(&anim, 350);
    lv_anim_set_reverse_duration(&anim, 180);
    // 

    lv_anim_start(&anim);
}

lv_obj_t *PipRenderer::create_face(lv_obj_t *screen){
    lv_obj_t *face = lv_obj_create(screen);
    lv_obj_remove_style_all(face);

    // фон
    lv_obj_set_style_bg_color(face, lv_color_hex(DEFAULT_BACKGROUND_HEX), 0);
    lv_obj_set_style_bg_opa(face, LV_OPA_COVER, 0);

    // lv_pct() говорит LVGL, что размер задан в процентах от доступной области родителя.
    lv_obj_set_size(face, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(face, false);

    return face;
}


PipRenderer::PipRenderer(lv_obj_t *screen)
    : face(create_face(screen)),
      left_eye(face, LEFT_EYE_X_PX, EYE_Y_PX, EYE_WIDTH_PX, EYE_HEIGHT_PX, lv_color_hex(DEFAULT_LEFT_EYE_HEX)),
      right_eye(face, RIGHT_EYE_X_PX, EYE_Y_PX, EYE_WIDTH_PX, EYE_HEIGHT_PX, lv_color_hex(DEFAULT_RIGHT_EYE_HEX))
{
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), 0);
}


void PipRenderer::look_right(){
    lv_obj_t *left_object = left_eye.get_object();
    lv_obj_t *right_object = right_eye.get_object();

    if (lv_anim_get(left_object, set_eye_x) || lv_anim_get(right_object, set_eye_x))
        return;

    lv_obj_update_layout(left_object);
    lv_obj_update_layout(right_object);

    int sdwig = 12;
    animate_eye_x(left_object,sdwig);
    animate_eye_x(right_object,sdwig);
};


void PipRenderer::set_screen_on(bool on) {
    if (!on) {
        reset_face();
    }
    lv_obj_set_hidden(face, !on);
}

void PipRenderer::reset_face() {
    lv_anim_timeline_delete(look_timeline);
    look_timeline = nullptr;
    lv_anim_delete(this, blink_frame);
    lv_anim_delete(this, blush_frame);
    left_eye.reset();
    right_eye.reset();
    lv_obj_set_style_bg_color(face, background_color, 0);
}

void PipRenderer::set_eye_colors(lv_color_t left, lv_color_t right) {
    left_eye.set_base_color(left);
    right_eye.set_base_color(right);
}

void PipRenderer::set_background_color(lv_color_t color) {
    background_color = color;
    lv_obj_set_style_bg_color(face, color, 0);
}

void PipRenderer::set_eye_offset(int dx, int dy){
    left_eye.set_offset(dx, dy);
    right_eye.set_offset(dx, dy);
};

void PipRenderer::blink_frame(void *renderer, int32_t percent) {
    PipRenderer* render = (PipRenderer*)renderer;
    render->left_eye.set_openness(percent);
    render->right_eye.set_openness(percent);
}

void PipRenderer::blink(){
    lv_anim_t anim;
    lv_anim_init(&anim);

    lv_anim_set_var(&anim, this);
    lv_anim_set_values(&anim, 100, 0);
    lv_anim_set_exec_cb(&anim, blink_frame);

    lv_anim_set_duration(&anim, BLINK_CLOSE_MS);
    lv_anim_set_reverse_delay(&anim, BLINK_CLOSED_MS);
    lv_anim_set_reverse_duration(&anim, BLINK_OPEN_MS);
    
    lv_anim_start(&anim);
};


void PipRenderer::show_calm() {
    left_eye.set_shape(EyeShape::Calm);
    right_eye.set_shape(EyeShape::Calm);
}

void PipRenderer::show_happy() {
    left_eye.set_shape(EyeShape::Happy);
    right_eye.set_shape(EyeShape::Happy);
}

void PipRenderer::look_around_finished(lv_anim_t *anim){
    auto *render = (PipRenderer *)(lv_anim_get_user_data(anim));
    EyeShape shape = lv_rand(0, 100) < 30 ? EyeShape::Calm : EyeShape::Happy;
    if (shape == EyeShape::Calm)
        render->show_calm();
    else
        render->show_happy();
    
}

void PipRenderer::look_around_frame(void *renderer, int32_t dx) {
    int right_dx = -dx;

    auto *render = (PipRenderer *)renderer;
    // LVGL передаёт смещение по X в пикселях. Высота глаз сохраняется.

    constexpr int TALL_EYE_HEIGHT_PX = 70;
    constexpr int SHORT_EYE_HEIGHT_PX = 30;


    int left_height = EYE_HEIGHT_PX;
    int right_height = EYE_HEIGHT_PX;

    int growth = TALL_EYE_HEIGHT_PX - EYE_HEIGHT_PX;
    int shrink = EYE_HEIGHT_PX - SHORT_EYE_HEIGHT_PX;

    if (dx < 0) 
        left_height += growth * (-dx) / LOOK_DISTANCE_PX;
    else 
        left_height -= shrink * dx / LOOK_DISTANCE_PX;

    if (right_dx < 0)
        right_height+= growth * (-right_dx) / LOOK_DISTANCE_PX;
    else 
        right_height -= shrink * right_dx / LOOK_DISTANCE_PX;

    render->left_eye.set_size(EYE_WIDTH_PX, left_height);
    render->right_eye.set_size(EYE_WIDTH_PX, right_height);

    render->set_eye_offset(dx, 0);
}

void PipRenderer::restore_capsules(lv_anim_t *anim) {
    auto *render = (PipRenderer *)lv_anim_get_user_data(anim);
    // render->blink();
    render->left_eye.set_shape(EyeShape::Capsule);
    render->right_eye.set_shape(EyeShape::Capsule);
    
}

void PipRenderer::look_around() {
    // lv_anim_set_values -- 	Задаёт откуда и куда
    // lv_anim_set_duration -- сколько длится движение
    // lv_anim_set_early_apply -- Говорит не применять начальное -10 раньше времени. Иначе второе движение заранее поставит глаза в -10, пока первое ещё везёт их влево.
    // lv_anim_timeline_add -- Сохраняет копию настроек и ставит движение на 840-ю мс от начала осмотра.

    constexpr int LOOK_LEFT_MS = 280;
    constexpr int PAUSE_LEFT_MS = 560;
    constexpr int LOOK_RIGHT_MS = 310;

    constexpr int PAUSE_RIGHT_MS = 550; 
    constexpr int RETURN_CENTER_MS = 220;

    constexpr int HOLD_ENDING_MS = 640;

    // Повторный двойной тап начинает осмотр заново.
    lv_anim_timeline_delete(look_timeline);
    // Каждый осмотр начинается с обычных глаз.
    left_eye.set_shape(EyeShape::Capsule);
    right_eye.set_shape(EyeShape::Capsule);
    look_timeline = lv_anim_timeline_create();

    lv_anim_t anim;
    lv_anim_init(&anim);
    lv_anim_set_var(&anim, this);
    lv_anim_set_exec_cb(&anim, look_around_frame);

    // С отметки 0 мс едем из центра влево.
    lv_anim_set_values(&anim, 0, -LOOK_DISTANCE_PX);
    lv_anim_set_duration(&anim, LOOK_LEFT_MS);
    lv_anim_timeline_add(look_timeline, 0, &anim);

    // Таймлайн сохранил копию первого движения. Теперь настраиваем второе.
    lv_anim_set_values(&anim, -LOOK_DISTANCE_PX, LOOK_DISTANCE_PX);
    lv_anim_set_duration(&anim, LOOK_RIGHT_MS);

    // Начальное смещение второго движения применяется только при его старте.
    lv_anim_set_early_apply(&anim, false);
    lv_anim_timeline_add(look_timeline, LOOK_LEFT_MS + PAUSE_LEFT_MS, &anim);

    lv_anim_set_values(&anim, LOOK_DISTANCE_PX, 0);
    lv_anim_set_duration(&anim, RETURN_CENTER_MS);

    // конечная анимаця
    lv_anim_set_user_data(&anim, this);
    lv_anim_set_completed_cb(&anim, look_around_finished);
    // ..
    
    lv_anim_timeline_add(look_timeline,LOOK_LEFT_MS + PAUSE_LEFT_MS + LOOK_RIGHT_MS + PAUSE_RIGHT_MS,&anim);

    // возращение обратно
    lv_anim_set_values(&anim, 0, 0);
    lv_anim_set_duration(&anim, HOLD_ENDING_MS);
    lv_anim_set_exec_cb(&anim, nullptr);
    lv_anim_set_completed_cb(&anim, restore_capsules);
    // lv_anim_delete(this, blink_frame);

    lv_anim_timeline_add(look_timeline,LOOK_LEFT_MS + PAUSE_LEFT_MS + LOOK_RIGHT_MS + PAUSE_RIGHT_MS + RETURN_CENTER_MS,&anim);
    lv_anim_timeline_start(look_timeline);
}

void PipRenderer::look_at(int x, int y, uint32_t elapsed_ms) {
    int center_x = (LEFT_EYE_X_PX + RIGHT_EYE_X_PX + EYE_WIDTH_PX) / 2;
    int center_y = EYE_Y_PX + EYE_HEIGHT_PX / 2;

    constexpr int FOLLOW_DIVISOR = 5;
    int dx = (x - center_x) / FOLLOW_DIVISOR;
    int dy = (y - center_y) / FOLLOW_DIVISOR;

    // чтоб не тепалось к первой точке
    constexpr int SLIDE_IN_MS = 150;
    int slide_ms = elapsed_ms < SLIDE_IN_MS?  (int)elapsed_ms : SLIDE_IN_MS;

    set_eye_offset(dx * slide_ms / SLIDE_IN_MS,dy * slide_ms / SLIDE_IN_MS);
    // set_eye_offset(dx, dy);
}; 

void PipRenderer::set_petting(bool active) {
    if (active) {
        show_calm();
    } else {
        left_eye.set_shape(EyeShape::Capsule);
        right_eye.set_shape(EyeShape::Capsule);
        blush();
    }
}

void PipRenderer::blush_frame(void *renderer, int32_t amount){
    constexpr uint32_t BLUSH_BG_HEX = 0x32191E;

    auto *render = (PipRenderer *)renderer;
    lv_color_t color = lv_color_mix(lv_color_hex(BLUSH_BG_HEX), render->background_color, amount);
    lv_obj_set_style_bg_color(render->face, color, 0);
};

void PipRenderer::blush(){
    lv_anim_t anim;
    lv_anim_init(&anim);

    lv_anim_set_var(&anim, this);
    lv_anim_set_values(&anim, 0, 255);
    lv_anim_set_exec_cb(&anim, blush_frame);

    lv_anim_set_duration(&anim, 1000); 
    lv_anim_set_reverse_delay(&anim, 600);
    lv_anim_set_reverse_duration(&anim, 450); 
    
    lv_anim_start(&anim);
};

void PipRenderer::hide_after_close(lv_anim_t *anim){
    auto *render = (PipRenderer *)lv_anim_get_user_data(anim);
    render->set_screen_on(false);
};

void PipRenderer::close_eyes_and_hide(){
    lv_anim_t anim;
    lv_anim_init(&anim);

    lv_anim_set_var(&anim, this);
    lv_anim_set_values(&anim, 100, 0);
    lv_anim_set_duration(&anim, 160);
    lv_anim_set_exec_cb(&anim, blink_frame);
    
    lv_anim_set_user_data(&anim, this);
    lv_anim_set_completed_cb(&anim, hide_after_close);
    lv_anim_start(&anim);
};

