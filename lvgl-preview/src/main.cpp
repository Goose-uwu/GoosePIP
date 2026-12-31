/**
 * @file main.c
 *
 * LVGL PC simulator.
 */

#include "lvgl/lvgl.h"
#include "hal.h"
#include "pip.hpp"
#include "pip_renderer.hpp"

#if HAS_UI
/* Header exported by the LVGL Editor into the ui/ folder */
#include "ui/ui.h"
#else
#include "lvgl/demos/lv_demos.h"
#endif

/* The LVGL Editor writes the UI's resolution into lv_conf.h */
#ifndef UI_HOR_RES
#define UI_HOR_RES 240
#endif
#ifndef UI_VER_RES
#define UI_VER_RES 240
#endif

#ifdef _WIN32
#include <windows.h>
static void msleep(uint32_t ms) { Sleep(ms); }
#else
#include <unistd.h>
static void msleep(uint32_t ms) { usleep(ms * 1000); }
#endif

#include <stdio.h>


struct Simulator {
    PipRenderer renderer;
    Pip pip{};
    uint32_t last_tick = lv_tick_get();
};

static void on_screen_click(lv_event_t *event){
    puts("click");

    // Eyes *eyes = static_cast<Eyes *>(lv_event_get_user_data(event));
    // eyes->pip.tap();
    auto *simulator = static_cast<Simulator *>(lv_event_get_user_data(event));
    simulator->pip.tap();

    // look_right(eyes->left, eyes->right);
};

static void on_pip_timer(lv_timer_t *timer){
    auto *simulator = static_cast<Simulator *>(lv_timer_get_user_data(timer));
    uint32_t now = lv_tick_get();

    Scene before = simulator->pip.get_scene();
    bool double_tap = simulator->pip.advance_time(now - simulator->last_tick);
    Scene after = simulator->pip.get_scene();

    if (before != after) {
        simulator->renderer.set_screen_on(after == Scene::Look);
    }

    if (double_tap && after == Scene::Look) {
        // simulator->renderer.look_right();
        simulator->renderer.blink();
    }

    simulator->last_tick = now;
}

int main(void)
{
    lv_init();

    /* Create the window and the input devices. Call it before lv_lock(): the
     * Win32 driver's window thread needs the lock while the window opens. */
    hal_init(UI_HOR_RES, UI_VER_RES);

    /* The Win32 driver runs its window on another thread, so build the UI
     * while holding the LVGL lock. Without an OS (SDL) this does nothing. */
    lv_lock();

#if HAS_UI
    /* Initialize the UI exported from the LVGL Pro Editor.
     * "A:ui" tells LVGL where the file-based assets (images, fonts) are,
     * relative to the working directory (the project root). */
    ui_init("A:ui");

    /* Load one of your screens, e.g.:
     *     lv_screen_load(home_create());
     */
#else
    /* No UI exported yet: run the widgets demo.
     * Export your UI from the LVGL Editor into ui/ to see it here. */
    lv_obj_set_style_bg_color(lv_screen_active(), lv_color_hex(0x121212), 0);
    
    // Первая строка берёт текущий экран, вторая делает его кликабельным, 
    // третья говорит LVGL вызвать on_screen_click при клике. NULL означает, 
    // что мы пока не передаём функции дополнительные данные. События LVGL
    lv_obj_t *screen = lv_screen_active();
    Simulator simulator{PipRenderer{screen}};

    // выключение 
    simulator.renderer.set_screen_on(false);

    lv_obj_set_clickable(screen, true);
    
    // добавил
    lv_timer_create(on_pip_timer, 10, &simulator);
    
    // 3 строка -> 
    lv_obj_add_event_cb(screen, on_screen_click, LV_EVENT_CLICKED, &simulator);
#endif

    lv_unlock();

    while(1) {
        uint32_t idle_ms = lv_timer_handler();
        if(idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        msleep(idle_ms);
    }

    return 0;
}
