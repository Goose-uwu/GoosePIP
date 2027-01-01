#pragma once

enum class Scene {
    Off, 
    Look
};

class Pip {
private:
    Scene scene = Scene::Off;
    long long current_time_ms = 0;

    int tap_count = 0;
    long long tap_deadline_ms = 0;
    long long scene_deadline_ms = 0;
    long long idle_animation_deadline_ms = 0;

    void schedule_idle(long long since_ms);
public:
    void tap();

    Scene get_scene() const;
    long long get_current_time_ms() const;

    bool advance_time(long long elapsed_ms, bool holding = false);
    bool take_idle_animation();
    void keep_screen_on_for(long long duration_ms);
    void restart_idle();
};

