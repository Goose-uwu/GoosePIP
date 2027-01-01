#pragma once

#include "lvgl_compat.hpp"

#include "cmath"
using std::sqrt;
using std::lround;

enum class EyeShape {
    Capsule,  // обычный глаз
    Calm,     // ∪
    Happy     // ^
};

class Eye
{
private:
    lv_obj_t *frame;

    lv_obj_t *opening;
    int lid_angle = 0;

    lv_obj_t* eye;     
    int base_x;     
    int base_y;     
    int base_width;     
    int base_height;     
    lv_color_t base_color;

    int width;
    int height;
    int offset_x = 0;
    int offset_y = 0;
    int openness = 100;
    EyeShape current_shape = EyeShape::Capsule;
    void update_position();

    lv_point_precise_t shape_points[7];
    lv_obj_t *shape_line;
    
public:
    Eye(lv_obj_t *parent, int x, int y, int width, int height, lv_color_t color);
    lv_obj_t *get_object() const;

    void set_offset(int dx, int dy);
    void set_size(int width, int height);
    void set_rotation(int degrees);
    void set_openness(int percent);
    void set_lid_angle(int degrees);
    void set_shape(EyeShape shape);
    void set_base_color(lv_color_t color);
    void set_color(lv_color_t color);
    void reset();

};
