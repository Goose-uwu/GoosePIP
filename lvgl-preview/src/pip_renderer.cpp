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

lv_obj_t *PipRenderer::create_face(lv_obj_t *screen){
    lv_obj_t *face = lv_obj_create(screen);
    lv_obj_remove_style_all(face);

    // фон
    lv_obj_set_style_bg_color(face, lv_color_hex(0x121212), 0);
    lv_obj_set_style_bg_opa(face, LV_OPA_COVER, 0);

    // lv_pct() говорит LVGL, что размер задан в процентах от доступной области родителя.
    lv_obj_set_size(face, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(face, false);

    return face;
}


PipRenderer::PipRenderer(lv_obj_t *screen) : face(create_face(screen)),
    left_eye(face, 77, 94, 26, 65, lv_color_hex(0x0088FF)), right_eye(face, 137, 94, 26, 65, lv_color_hex(0xFF9A00)) 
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
    lv_obj_set_hidden(face, !on);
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

    lv_anim_set_duration(&anim, 160); // медленнее закрывается.
    lv_anim_set_reverse_delay(&anim, 80); // держит глаза закрытыми.
    lv_anim_set_reverse_duration(&anim, 230); // медленнее открывается.
    
    lv_anim_start(&anim);
};
