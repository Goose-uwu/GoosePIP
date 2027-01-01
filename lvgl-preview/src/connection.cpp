#include "connection.hpp"

Connection::Connection(lv_obj_t *screen) : renderer(screen), settings(screen, renderer) {
    constexpr uint32_t PIP_TIMER_PERIOD_MS = 10;

    renderer.set_screen_on(false);
    lv_obj_set_clickable(screen, true);

    // LVGL передаст этот объект обоим обработчикам через user_data.
    lv_timer_create(on_pip_timer, PIP_TIMER_PERIOD_MS, this);

    lv_obj_add_event_cb(screen, on_screen_click, LV_EVENT_SHORT_CLICKED, this);

    lv_obj_add_event_cb(screen, on_screen_hold, LV_EVENT_LONG_PRESSED, this);
    lv_obj_add_event_cb(screen, on_screen_hold, LV_EVENT_PRESSING, this);

    lv_obj_add_event_cb(screen, on_screen_release, LV_EVENT_RELEASED, this);
}

void Connection::on_screen_click(lv_event_t *event) {
    puts("click");
    auto *connection = (Connection *)lv_event_get_user_data(event);
    connection->pip.tap();
}

void Connection::on_pip_timer(lv_timer_t *timer) {
    auto *connection = (Connection *)lv_timer_get_user_data(timer);
    uint32_t now = lv_tick_get();
    uint32_t elapsed_ms = now - connection->last_tick;
    connection->last_tick = now;

    // Пока открыт отдельный экран настроек, Пип ждёт нашего возвращения.
    if (connection->settings.is_open()) {
        connection->holding = false;
        connection->petting_active = false;
        connection->pip.restart_idle();
        return;
    }

    Scene before = connection->pip.get_scene();
    bool double_tap = connection->pip.advance_time(elapsed_ms, connection->holding);
    Scene after = connection->pip.get_scene();

    if (before != after) {
        connection->settings.set_launcher_visible(after == Scene::Look);
        if (after == Scene::Off) {
            connection->renderer.close_eyes_and_hide();
        } else {
            connection->renderer.set_screen_on(true);
        }
    }
    
    if (double_tap && after == Scene::Look) {
        connection->renderer.look_around();
    }
    if (connection->pip.take_idle_animation()) {
        constexpr uint32_t PORTAL_CHANCE_PERCENT = 30;
        if (lv_rand(0, 99) < PORTAL_CHANCE_PERCENT) {
            uint32_t animation_ms = connection->renderer.play_portal();
            connection->pip.keep_screen_on_for(animation_ms);
        } else {
            connection->renderer.blink();
        }
    }
}

void Connection::on_screen_hold(lv_event_t *event){
    constexpr int STROKE_DISTANCE_PX = 5;

    auto *connection = (Connection *)lv_event_get_user_data(event);
    if (connection->pip.get_scene() == Scene::Look) {

        lv_indev_t *pointer = lv_event_get_indev(event);
        if (pointer) {
            lv_point_t point{};
            lv_indev_get_point(pointer, &point);

            if (lv_event_get_code(event) == LV_EVENT_LONG_PRESSED) {
                connection->last_stroke_direction = 0;
                connection->holding = true;
                connection->stroke_start_x = point.x;
                
                connection->hold_started_at = lv_tick_get();
                puts("Hold");
            }
            if (connection->holding) {
                connection->renderer.look_at(point.x, point.y, lv_tick_elaps(connection->hold_started_at));
                printf("x = %d, y = %d\n", int(point.x), int(point.y));

                int stroke_dx = point.x - connection->stroke_start_x;
                if (stroke_dx >= STROKE_DISTANCE_PX || stroke_dx <= -STROKE_DISTANCE_PX) {
                    puts("Stroke");
                    connection->stroke_start_x = point.x;
                    int direction = stroke_dx > 0 ? 1 : -1;
                    if (connection->last_stroke_direction != 0 && connection->last_stroke_direction != direction) {
                        puts("Reverse");
                        connection->renderer.set_petting(true);

                        constexpr uint32_t PETTING_GAP_MS = 700;
                        constexpr uint32_t BLUSH_AFTER_MS = 2000;
                        uint32_t now = lv_tick_get();

                        if (!connection->petting_active || now - connection->last_reverse_at > PETTING_GAP_MS) {
                            connection->petting_active = true;
                            connection->petting_started_at = now;
                            connection->blush_shown = false;
                        }
                        connection->last_reverse_at = now;
                        if (!connection->blush_shown && now - connection->petting_started_at >= BLUSH_AFTER_MS) {
                            connection->renderer.blush();
                            connection->blush_shown = true;
                        }

                        connection->last_stroke_direction = direction;
                    }
                    connection->last_stroke_direction = direction;
                }
                
            };
        }
    }
};

void Connection::on_screen_release(lv_event_t *event){
    auto *connection = (Connection *)lv_event_get_user_data(event);
    if (connection->holding) {
        connection->holding = false;
        connection->renderer.set_eye_offset(0, 0);
        connection->renderer.set_petting(false);
        puts("Release");        
    }
};
