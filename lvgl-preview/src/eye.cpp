#include "eye.hpp"

#include <algorithm>
using std::clamp;

Eye::Eye(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t color)
    : base_x(x), base_y(y), base_width(width), base_height(height), base_color(color), 
    width(width), height(height)
{
    frame = lv_obj_create(parent);
    lv_obj_remove_style_all(frame);
    lv_obj_set_size(frame, base_width, base_height);
    lv_obj_set_pos(frame, base_x, base_y);
    lv_obj_set_clickable(frame, false);
    lv_obj_set_scrollable(frame, false);

    opening = lv_obj_create(frame);
    lv_obj_remove_style_all(opening);
    lv_obj_set_size(opening, base_width, base_height);
    lv_obj_set_pos(opening, 0, 0);
    lv_obj_set_clickable(opening, false);
    lv_obj_set_scrollable(opening, false);
    lv_obj_set_overflow_visible(opening, false);

    eye = lv_obj_create(opening);
    lv_obj_set_clickable(eye, false);
    lv_obj_set_size(eye, base_width, base_height);
    lv_obj_set_pos(eye, 0, 0);
    lv_obj_set_style_bg_color(eye, base_color, 0);
    lv_obj_set_style_radius(eye, LV_RADIUS_CIRCLE, 0);
    lv_obj_set_style_border_width(eye, 0, 0);

    lv_obj_set_style_transform_pivot_x(frame, lv_pct(50), 0);
    lv_obj_set_style_transform_pivot_y(frame, lv_pct(50), 0);

    shape_line = lv_line_create(frame);
    lv_obj_remove_style_all(shape_line);
    lv_obj_set_pos(shape_line, 0, 0);
    lv_obj_set_style_line_color(shape_line, base_color, 0);
    lv_obj_set_style_line_width(shape_line, 10, 0);
    lv_obj_set_style_line_rounded(shape_line, true, 0);
    lv_obj_set_hidden(shape_line, true);
}

lv_obj_t *Eye::get_object() const {
    return frame;
}

void Eye::update_position() {
    int x = base_x + offset_x + (base_width - width) / 2;
    int y = base_y + offset_y + (base_height - height) / 2;

    lv_obj_set_pos(frame, x, y);
};

void Eye::set_offset(int dx, int dy) {
    offset_x = dx;
    offset_y = dy;
    update_position();
}

void Eye::set_size(int new_width, int new_height) {
    width = new_width;
    height = new_height;
    lv_obj_set_size(frame, width, height);
    lv_obj_set_size(eye, width, height);
    set_openness(openness);
    update_position();
}

void Eye::set_rotation(int degrees) {
    lv_obj_set_style_transform_rotation(frame, degrees * 10, 0);
}

void Eye::set_openness(int percent) {
    openness = clamp(percent, 0, 100);
    int visible = height * openness / 100;
    int covered = height - visible;

    // запас по бокам и снизу.
    lv_obj_set_pos(opening, -height, covered);
    lv_obj_set_size(opening, width + 2 * height, height + width);
    lv_obj_set_pos(eye, height, -covered);

    // общая точка поворота в координатах каждого объекта.
    lv_obj_set_style_transform_pivot_x(opening, height + width / 2, 0);
    lv_obj_set_style_transform_pivot_y(opening, 0, 0);

    lv_obj_set_style_transform_pivot_x(eye, width / 2, 0);
    lv_obj_set_style_transform_pivot_y(eye, covered, 0);

    // поворот на противоположные углы
    int angle = openness == 100 ? 0 : lid_angle;
    lv_obj_set_style_transform_rotation(opening, angle * 10, 0);
    lv_obj_set_style_transform_rotation(eye, -angle * 10, 0);

    lv_obj_set_hidden(opening, current_shape != EyeShape::Capsule || visible == 0);
}

void Eye::set_lid_angle(int degrees) {
    lid_angle = degrees;
    set_openness(openness);
}

void Eye::set_shape(EyeShape shape) {
    if (shape == EyeShape::Capsule) {
        current_shape = EyeShape::Capsule;
        lv_obj_set_hidden(shape_line, true);
        set_openness(openness);
        return;
    }

    int point_count;
    if (shape == EyeShape::Calm) {
        point_count = 7;
        for (int i = 0; i < point_count; ++i) {
            int x = 4 + 3 * i;
            int dx = x - 13;
            int y = 32 + (int)(lround(sqrt(81 - dx * dx)));
            shape_points[i] = {x, y};
        }
    } else if (shape == EyeShape::Happy) {
        point_count = 3;
        for (int i = 0; i < point_count; ++i) {
            int x = 4 + 9 * i;
            int y = 28 + 10 * abs(i - 1);
            shape_points[i] = {x, y};
        }
    } else {
        return;
    }

    current_shape = shape;
    lv_line_set_points(shape_line, shape_points, point_count);
    lv_obj_set_hidden(shape_line, false);  // показать линию
    lv_obj_set_hidden(opening, true);      // скрыть капсулу внутри opening
}

void Eye::set_base_color(lv_color_t color) {
    base_color = color;
    set_color(color);
}

void Eye::set_color(lv_color_t color) {
    lv_obj_set_style_bg_color(eye, color, 0);
    lv_obj_set_style_line_color(shape_line, color, 0);
}

void Eye::reset() {
    set_offset(0, 0);
    set_size(base_width, base_height);
    set_rotation(0);
    set_lid_angle(0);
    set_openness(100);
    set_shape(EyeShape::Capsule);
    set_color(base_color);
}
