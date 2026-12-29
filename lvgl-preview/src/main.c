/**
 * @file main.c
 *
 * LVGL PC simulator.
 */

#include "lvgl/lvgl.h"
#include "hal.h"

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


static void set_eye_x(void *eye, int32_t x){
    lv_obj_set_x(eye, x);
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

static lv_obj_t *create_eye(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t color) {
    lv_obj_t *eye = lv_obj_create(parent);
    lv_obj_set_size(eye, width, height);
    lv_obj_set_pos(eye, x, y);
    lv_obj_set_style_bg_color(eye, color, 0);
    lv_obj_set_style_radius(eye, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(eye, 0, 0);
    return eye;
}

static void look_right(lv_obj_t *left_eye, lv_obj_t *right_eye){
    if (lv_anim_get(left_eye, set_eye_x) || lv_anim_get(right_eye, set_eye_x)) {
        return;
    }
    lv_obj_update_layout(left_eye);
    lv_obj_update_layout(right_eye);

    int sdwig = 12;
    // lv_obj_set_x(left_eye, lv_obj_get_x(left_eye) + sdwig);
    // lv_obj_set_x(right_eye, lv_obj_get_x(right_eye) + sdwig);
    animate_eye_x(left_eye,sdwig);
    animate_eye_x(right_eye,sdwig);
};

typedef struct {
    lv_obj_t *left;
    lv_obj_t *right;
} Eyes;


static void on_screen_click(lv_event_t *event){
    // puts("click");

    Eyes *eyes = lv_event_get_user_data(event);
    look_right(eyes->left, eyes->right);
};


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

    lv_obj_t *left_eye = create_eye(lv_screen_active(), 86, 113, 17, 43, lv_color_hex(0x0088FF));
    lv_obj_t *right_eye = create_eye(lv_screen_active(), 136, 113, 17, 43, lv_color_hex(0xFF9A00));
    Eyes eyes = {left_eye, right_eye};

    // Первая строка берёт текущий экран, вторая делает его кликабельным, 
    // третья говорит LVGL вызвать on_screen_click при клике. NULL означает, 
    // что мы пока не передаём функции дополнительные данные. События LVGL
    lv_obj_t *screen = lv_screen_active();
    lv_obj_set_clickable(screen, true);
    lv_obj_add_event_cb(screen, on_screen_click, LV_EVENT_CLICKED, &eyes);
#endif

    lv_unlock();

    while(1) {
        uint32_t idle_ms = lv_timer_handler();
        if(idle_ms == LV_NO_TIMER_READY) idle_ms = LV_DEF_REFR_PERIOD;
        msleep(idle_ms);
    }

    return 0;
}
