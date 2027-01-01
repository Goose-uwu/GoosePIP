#pragma once

#include "lvgl/lvgl.h"

// В примере Waveshare с LVGL 9.5 эти свойства задаются через общий метод.
#if LVGL_VERSION_MAJOR == 9 && LVGL_VERSION_MINOR == 5
inline void lv_obj_set_clickable(lv_obj_t *obj, bool value) {
    lv_obj_set_flag(obj, LV_OBJ_FLAG_CLICKABLE, value);
}

inline void lv_obj_set_scrollable(lv_obj_t *obj, bool value) {
    lv_obj_set_flag(obj, LV_OBJ_FLAG_SCROLLABLE, value);
}

inline void lv_obj_set_overflow_visible(lv_obj_t *obj, bool value) {
    lv_obj_set_flag(obj, LV_OBJ_FLAG_OVERFLOW_VISIBLE, value);
}

inline void lv_obj_set_hidden(lv_obj_t *obj, bool value) {
    lv_obj_set_flag(obj, LV_OBJ_FLAG_HIDDEN, value);
}
#endif
