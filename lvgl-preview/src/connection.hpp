#pragma once

#include "lvgl/lvgl.h"
#include "pip.hpp"
#include "pip_renderer.hpp"
#include "settings_menu.hpp"

#include <cstdio>
using std::puts;

class Connection {
private:
    PipRenderer renderer;
    SettingsMenu settings;
    Pip pip{};
    uint32_t last_tick = lv_tick_get();

    static void on_screen_click(lv_event_t *event);
    static void on_pip_timer(lv_timer_t *timer);

    bool holding = false;
    static void on_screen_hold(lv_event_t *event);
    static void on_screen_release(lv_event_t *event);

    uint32_t hold_started_at = 0;
    int stroke_start_x = 0;
    int last_stroke_direction = 0;

    bool petting_active = false;
    bool blush_shown = false;
    uint32_t petting_started_at = 0;
    uint32_t last_reverse_at = 0;
public:
    explicit Connection(lv_obj_t *screen);

};
