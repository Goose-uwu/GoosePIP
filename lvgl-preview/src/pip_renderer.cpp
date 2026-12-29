#include "pip_renderer.hpp"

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

static lv_obj_t *create_eye(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t color) {
    lv_obj_t *eye = lv_obj_create(parent);
    lv_obj_set_size(eye, width, height);
    lv_obj_set_pos(eye, x, y);
    lv_obj_set_style_bg_color(eye, color, 0);
    lv_obj_set_style_radius(eye, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(eye, 0, 0);
    return eye;
}

PipRenderer::PipRenderer(lv_obj_t *screen) {
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x000000), 0);

    face = lv_obj_create(screen);
    lv_obj_remove_style_all(face);

    // фон
    lv_obj_set_style_bg_color(face, lv_color_hex(0x121212), 0);
    lv_obj_set_style_bg_opa(face, LV_OPA_COVER, 0);

    // lv_pct() говорит LVGL, что размер задан в процентах от доступной области родителя.
    lv_obj_set_size(face, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(face, false);

    left_eye = create_eye(face, 77, 94, 26, 65, lv_color_hex(0x0088FF));
    right_eye = create_eye(face, 137, 94, 26, 65, lv_color_hex(0xFF9A00));
}


void PipRenderer::look_right(){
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


void PipRenderer::set_screen_on(bool on) {
    lv_obj_set_hidden(face, !on);
}