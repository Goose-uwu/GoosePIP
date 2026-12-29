#pragma once

#include "lvgl/lvgl.h"

class PipRenderer {
private:
    lv_obj_t *left_eye;
    lv_obj_t *right_eye;

    lv_obj_t *face;

public:
    explicit PipRenderer(lv_obj_t *screen);
    void look_right();

    void set_screen_on(bool on);

    void set_eye_offset(int dx, int dy);


};

