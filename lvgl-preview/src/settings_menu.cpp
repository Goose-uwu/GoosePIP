#include "settings_menu.hpp"
#include "hal.h"

static constexpr int PAGE_WIDTH = 208;
static constexpr int SLIDER_WIDTH = 190;
static constexpr int MIN_BRIGHTNESS = 20;

static constexpr uint32_t MENU_BACKGROUND = 0x17141C;
static constexpr uint32_t BUTTON_COLOR = 0x322A3D;
static constexpr uint32_t ACCENT_COLOR = 0xC5A3FF;
static constexpr uint32_t TEXT_COLOR = 0xF5EEF9;

static constexpr const char *COLOR_NAMES[] = {"Left eye", "Right eye", "Background"};
static constexpr const char *COLOR_BUTTONS[] = {"Left eye", "Right eye", "Backdrop"};

static lv_obj_t *create_label(lv_obj_t *parent, const char *text, int x, int y) {
    lv_obj_t *label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_color(label, lv_color_hex(TEXT_COLOR), 0);
    lv_obj_set_pos(label, x, y);
    return label;
}

static lv_obj_t *create_button(lv_obj_t *parent, const char *text, int width, int height) {
    lv_obj_t *button = lv_button_create(parent);
    lv_obj_set_size(button, width, height);
    lv_obj_set_style_radius(button, 8, 0);
    lv_obj_set_style_pad_all(button, 0, 0);
    lv_obj_set_style_bg_color(button, lv_color_hex(BUTTON_COLOR), 0);
    lv_obj_set_style_bg_color(button, lv_color_hex(0x50415F), LV_STATE_PRESSED);
    lv_obj_set_style_shadow_width(button, 0, 0);
    lv_obj_t *label = create_label(button, text, 0, 0);
    lv_obj_center(label);
    return button;
}

static lv_obj_t *create_page(lv_obj_t *screen) {
    lv_obj_t *page = lv_obj_create(screen);
    lv_obj_remove_style_all(page);
    lv_obj_set_scrollable(page, false);
    lv_obj_set_size(page, PAGE_WIDTH, 216);
    lv_obj_center(page);
    return page;
}

static lv_obj_t *create_swatch(lv_obj_t *parent, int width, int height) {
    lv_obj_t *swatch = lv_obj_create(parent);
    lv_obj_remove_style_all(swatch);
    lv_obj_set_clickable(swatch, false);
    lv_obj_set_scrollable(swatch, false);
    lv_obj_set_size(swatch, width, height);
    lv_obj_set_style_radius(swatch, 4, 0);
    lv_obj_set_style_bg_opa(swatch, LV_OPA_COVER, 0);
    return swatch;
}

SettingsMenu::SettingsMenu(lv_obj_t *home_screen, PipRenderer &renderer)
    : home_screen(home_screen), renderer(renderer) {
    launcher = create_button(home_screen, LV_SYMBOL_SETTINGS, 36, 34);
    lv_obj_align(launcher, LV_ALIGN_TOP_RIGHT, -10, 10);
    lv_obj_add_event_cb(launcher, on_open, LV_EVENT_CLICKED, this);
    set_launcher_visible(false);

    // Верхний слой затемняет оба экрана и пропускает касания к виджетам под ним.
    lv_obj_t *top_layer = lv_display_get_layer_top(lv_obj_get_display(home_screen));
    shade = lv_obj_create(top_layer);
    lv_obj_remove_style_all(shade);
    lv_obj_set_size(shade, lv_pct(100), lv_pct(100));
    lv_obj_set_clickable(shade, false);
    lv_obj_set_scrollable(shade, false);
    lv_obj_set_style_bg_color(shade, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(shade, LV_OPA_TRANSP, 0);
}

bool SettingsMenu::is_open() const {
    return screen != nullptr;
}

void SettingsMenu::set_launcher_visible(bool visible) {
    lv_obj_set_hidden(launcher, !visible);
}

SettingsMenu::Slider SettingsMenu::create_slider(lv_obj_t *page, const char *name, int y,
                                                  int min, int max, int initial,
                                                  lv_event_cb_t on_change) {
    create_label(page, name, 0, y);
    lv_obj_t *value = create_label(page, "", 0, y);
    lv_obj_set_width(value, PAGE_WIDTH);
    lv_obj_set_style_text_align(value, LV_TEXT_ALIGN_RIGHT, 0);
    lv_label_set_text_fmt(value, max == 100 ? "%d%%" : "%d", initial);

    lv_obj_t *slider = lv_slider_create(page);
    lv_obj_set_size(slider, SLIDER_WIDTH, 6);
    lv_obj_set_pos(slider, (PAGE_WIDTH - SLIDER_WIDTH) / 2, y + 23);
    lv_slider_set_range(slider, min, max);
    lv_slider_set_value(slider, initial, LV_ANIM_OFF);
    lv_obj_set_ext_click_area(slider, 8);
    lv_obj_set_style_bg_color(slider, lv_color_hex(BUTTON_COLOR), LV_PART_MAIN);
    lv_obj_set_style_bg_color(slider, lv_color_hex(ACCENT_COLOR), LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(slider, lv_color_hex(ACCENT_COLOR), LV_PART_KNOB);
    lv_obj_set_style_pad_all(slider, 5, LV_PART_KNOB);
    lv_obj_add_event_cb(slider, on_change, LV_EVENT_VALUE_CHANGED, this);
    return {slider, value};
}

void SettingsMenu::open() {
    renderer.reset_face();
    screen = lv_obj_create(nullptr);
    lv_obj_set_scrollable(screen, false);
    lv_obj_set_style_bg_color(screen, lv_color_hex(MENU_BACKGROUND), 0);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, 0);
    main_page = create_page(screen);
    color_page = create_page(screen);
    lv_obj_set_hidden(color_page, true);

    lv_obj_t *back = create_button(main_page, LV_SYMBOL_LEFT, 32, 30);
    lv_obj_add_event_cb(back, on_close, LV_EVENT_CLICKED, this);
    lv_obj_t *title = create_label(main_page, "Settings", 44, 5);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, 0);

    brightness_slider = create_slider(main_page, "Brightness", 43, MIN_BRIGHTNESS, 100,
                                      brightness, on_brightness_change);
    volume_slider = create_slider(main_page, "Volume", 89, 0, 100, volume, on_volume_change);
#if LV_USE_SDL && !LV_USE_WINDOWS
    lv_obj_t *preview = create_button(main_page, LV_SYMBOL_PLAY "  Test sound", 106, 28);
    lv_obj_set_pos(preview, 0, 126);
    lv_obj_add_event_cb(preview, on_volume_preview, LV_EVENT_CLICKED, this);
#endif

    for (int i = 0; i < ColorCount; ++i) {
        const int button_width = 66;
        lv_obj_t *button = create_button(main_page, COLOR_BUTTONS[i], button_width, 49);
        lv_obj_set_pos(button, i * (button_width + 5), 164);
        lv_obj_t *label = lv_obj_get_child(button, 0);
        lv_obj_set_style_text_font(label, &lv_font_montserrat_12, 0);
        lv_obj_align(label, LV_ALIGN_BOTTOM_MID, 0, -4);
        color_buttons[i] = button;

        color_swatches[i] = create_swatch(button, 48, 16);
        lv_obj_align(color_swatches[i], LV_ALIGN_TOP_MID, 0, 7);
        lv_obj_set_style_bg_color(color_swatches[i], lv_color_hex(colors[i]), 0);
        lv_obj_add_event_cb(button, on_color_open, LV_EVENT_CLICKED, this);
    }

    lv_obj_t *color_back = create_button(color_page, LV_SYMBOL_LEFT, 32, 30);
    lv_obj_add_event_cb(color_back, on_color_back, LV_EVENT_CLICKED, this);
    color_title = create_label(color_page, "", 44, 5);
    lv_obj_set_style_text_font(color_title, &lv_font_montserrat_16, 0);
    color_sample = create_swatch(color_page, 120, 25);
    lv_obj_set_pos(color_sample, 0, 42);
    color_hex = create_label(color_page, "", 132, 47);
    rgb_sliders[0] = create_slider(color_page, "Red", 80, 0, 255, 0, on_rgb_change);
    rgb_sliders[1] = create_slider(color_page, "Green", 125, 0, 255, 0, on_rgb_change);
    rgb_sliders[2] = create_slider(color_page, "Blue", 170, 0, 255, 0, on_rgb_change);

    lv_screen_load(screen);
    lv_obj_update_layout(screen);
}

void SettingsMenu::close() {
    lv_screen_load(home_screen);
    lv_obj_delete_async(screen);
    screen = nullptr;
}

void SettingsMenu::open_color(ColorSlot slot) {
    selected_color = slot;
    lv_label_set_text(color_title, COLOR_NAMES[slot]);
    const uint32_t color = colors[slot];
    lv_slider_set_value(rgb_sliders[0].widget, (color >> 16) & 255, LV_ANIM_OFF);
    lv_slider_set_value(rgb_sliders[1].widget, (color >> 8) & 255, LV_ANIM_OFF);
    lv_slider_set_value(rgb_sliders[2].widget, color & 255, LV_ANIM_OFF);
    update_color_preview();
    lv_obj_set_hidden(main_page, true);
    lv_obj_set_hidden(color_page, false);
}

void SettingsMenu::update_color_preview() {
    uint32_t color = 0;
    for (const Slider &channel : rgb_sliders) {
        int value = lv_slider_get_value(channel.widget);
        lv_label_set_text_fmt(channel.value, "%d", value);
        color = (color << 8) | value;
    }

    colors[selected_color] = color;
    const lv_color_t preview = lv_color_hex(color);
    lv_obj_set_style_bg_color(color_sample, preview, 0);
    lv_obj_set_style_bg_color(color_swatches[selected_color], preview, 0);
    lv_label_set_text_fmt(color_hex, "#%06X", static_cast<unsigned>(color));
}

void SettingsMenu::on_open(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    menu->open();
}

void SettingsMenu::on_close(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    menu->close();
}

void SettingsMenu::on_color_open(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    lv_obj_t *button = lv_event_get_target_obj(event);
    for (int i = 0; i < ColorCount; ++i) {
        if (button == menu->color_buttons[i]) {
            menu->open_color(static_cast<ColorSlot>(i));
            return;
        }
    }
}

void SettingsMenu::on_color_back(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    lv_obj_set_hidden(menu->color_page, true);
    lv_obj_set_hidden(menu->main_page, false);
}

void SettingsMenu::on_rgb_change(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    menu->update_color_preview();
    menu->renderer.set_eye_colors(lv_color_hex(menu->colors[LeftEye]), lv_color_hex(menu->colors[RightEye]));
    menu->renderer.set_background_color(lv_color_hex(menu->colors[Background]));
}

void SettingsMenu::on_brightness_change(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    menu->brightness = lv_slider_get_value(menu->brightness_slider.widget);
    lv_label_set_text_fmt(menu->brightness_slider.value, "%d%%", menu->brightness);
    lv_obj_set_style_bg_opa(menu->shade, (100 - menu->brightness) * LV_OPA_COVER / 100, 0);
}

void SettingsMenu::on_volume_change(lv_event_t *event) {
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    menu->volume = lv_slider_get_value(menu->volume_slider.widget);
    lv_label_set_text_fmt(menu->volume_slider.value, "%d%%", menu->volume);
}

void SettingsMenu::on_volume_preview(lv_event_t *event) {
#if LV_USE_SDL && !LV_USE_WINDOWS
    auto *menu = static_cast<SettingsMenu *>(lv_event_get_user_data(event));
    hal_preview_volume(menu->volume);
#else
    (void)event;
#endif
}
