#pragma once

#include "pip_renderer.hpp"

class SettingsMenu {
public:
    SettingsMenu(lv_obj_t *home_screen, PipRenderer &renderer);

    bool is_open() const;
    void set_launcher_visible(bool visible);

private:
    enum ColorSlot { LeftEye, RightEye, Background, ColorCount };

    struct Slider {
        lv_obj_t *widget;
        lv_obj_t *value;
    };

    lv_obj_t *home_screen;
    PipRenderer &renderer;
    lv_obj_t *launcher;
    lv_obj_t *shade;
    lv_obj_t *screen = nullptr;
    lv_obj_t *main_page;
    lv_obj_t *color_page;
    lv_obj_t *color_title;
    lv_obj_t *color_sample;
    lv_obj_t *color_hex;
    lv_obj_t *color_buttons[ColorCount];
    lv_obj_t *color_swatches[ColorCount];
    Slider brightness_slider;
    Slider volume_slider;
    Slider rgb_sliders[3];

    int brightness = 100;
    int volume = 60;
    uint32_t colors[ColorCount] = {
        PipRenderer::DEFAULT_LEFT_EYE_HEX,
        PipRenderer::DEFAULT_RIGHT_EYE_HEX,
        PipRenderer::DEFAULT_BACKGROUND_HEX,
    };
    ColorSlot selected_color = LeftEye;

    void open();
    void close();
    void open_color(ColorSlot slot);
    void update_color_preview();
    Slider create_slider(lv_obj_t *page, const char *name, int y, int min, int max,
                         int initial, lv_event_cb_t on_change);

    static void on_open(lv_event_t *event);
    static void on_close(lv_event_t *event);
    static void on_color_open(lv_event_t *event);
    static void on_color_back(lv_event_t *event);
    static void on_rgb_change(lv_event_t *event);
    static void on_brightness_change(lv_event_t *event);
    static void on_volume_change(lv_event_t *event);
    static void on_volume_preview(lv_event_t *event);
};
