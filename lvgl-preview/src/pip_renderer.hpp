#pragma once

#include "lvgl/lvgl.h"
#include "eye.hpp"

class PipRenderer {
private:
    lv_obj_t *face;

    Eye left_eye;
    Eye right_eye;

    static lv_obj_t *create_face(lv_obj_t *screen);
    static void blink_frame(void *renderer, int32_t percent);
public:
    explicit PipRenderer(lv_obj_t *screen);
    void look_right();

    void set_screen_on(bool on);

    void set_eye_offset(int dx, int dy);
    void blink();
};

