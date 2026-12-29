#pragma once
#include "types.hpp"

class Pip {
private:
    Scene scene = Scene::Off;
    long long current_time_ms = 0;

    int tap_count = 0;
    long long tap_deadline_ms = 0;

    long long scene_deadline_ms = 0;
public:
    void tap();

    Scene get_scene() const;
    long long get_current_time_ms() const;

    bool advance_time(long long elapsed_ms);
};

