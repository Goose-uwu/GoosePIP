#pragma once

#include "lvgl/lvgl.h"
#include "eye.hpp"

class PipRenderer {
private:
    // Обычные размеры и положение глаз в макете 240 × 240.
    static constexpr int EYE_WIDTH_PX = 26;
    static constexpr int EYE_HEIGHT_PX = 65;
    static constexpr int LEFT_EYE_X_PX = 77;
    static constexpr int RIGHT_EYE_X_PX = 137;
    static constexpr int EYE_Y_PX = 94;

    static constexpr int BLINK_CLOSE_MS = 160;
    static constexpr int BLINK_CLOSED_MS = 80;
    static constexpr int BLINK_OPEN_MS = 230;

    lv_obj_t *face;

    Eye left_eye;
    Eye right_eye;
    lv_color_t background_color = lv_color_hex(DEFAULT_BACKGROUND_HEX);

    lv_anim_timeline_t *look_timeline = nullptr;

    static lv_obj_t *create_face(lv_obj_t *screen);
    static void blink_frame(void *renderer, int32_t percent);
    static void look_around_frame(void *renderer, int32_t dx);

    void show_calm();
    void show_happy();
    static void look_around_finished(lv_anim_t *anim);
    static void restore_capsules(lv_anim_t *anim);
    static void hide_after_close(lv_anim_t *anim);
    
public:
    static constexpr uint32_t DEFAULT_LEFT_EYE_HEX = 0x0088FF;
    static constexpr uint32_t DEFAULT_RIGHT_EYE_HEX = 0xFF9A00;
    static constexpr uint32_t DEFAULT_BACKGROUND_HEX = 0x121212;

    explicit PipRenderer(lv_obj_t *screen);
    void look_right();

    void blink();
    void look_around();

    void set_screen_on(bool on);
    void reset_face();
    void set_eye_colors(lv_color_t left, lv_color_t right);
    void set_background_color(lv_color_t color);
    void set_eye_offset(int dx, int dy);

    void look_at(int x, int y, uint32_t elapsed_ms);
    void set_petting(bool active);
    static void blush_frame(void *renderer, int32_t amount);
    void blush();
    void close_eyes_and_hide();

    // от ии
    uint32_t play_portal();

private: // от ии 
    lv_obj_t *portal_ball = nullptr;
    static void portal_frame(void *renderer, int32_t elapsed_ms);
    static void portal_finished(lv_anim_t *anim);
    static void portal_cleanup(lv_anim_t *anim);
};

