#include "pip.hpp"

long long Pip::get_current_time_ms() const{
    return current_time_ms;
}

Scene Pip::get_scene() const{
    return scene;
};

void Pip::tap(){
    tap_count++;
    tap_deadline_ms = current_time_ms + 300;
};

void Pip::schedule_idle(long long since_ms) {
    constexpr int SCREEN_IDLE_MS = 10000;
    constexpr int IDLE_ANIMATION_MS = 5000;
    scene_deadline_ms = since_ms + SCREEN_IDLE_MS;
    idle_animation_deadline_ms = since_ms + IDLE_ANIMATION_MS;
}

void Pip::restart_idle() {
    tap_count = 0;
    if (scene == Scene::Look) {
        schedule_idle(current_time_ms);
    }
}

bool Pip::advance_time(long long elapsed_ms, bool holding){
    bool double_tap = false;

    current_time_ms+=elapsed_ms;
    if (tap_count > 0 && current_time_ms >= tap_deadline_ms) {
        if (tap_count == 2) {
            scene = Scene::Look;
            schedule_idle(tap_deadline_ms);

            double_tap = true;
        }
        tap_count = 0;
    }

    if (scene == Scene::Look && holding) {
        schedule_idle(current_time_ms);
    }

    if (scene == Scene::Look &&  current_time_ms >= scene_deadline_ms) {
        scene = Scene::Off;
    }
    
    return double_tap;
};

bool Pip::take_idle_animation() {
    if (scene != Scene::Look || idle_animation_deadline_ms == 0 ||
        current_time_ms < idle_animation_deadline_ms) {
        return false;
    }

    idle_animation_deadline_ms = 0;
    return true;
}

void Pip::keep_screen_on_for(long long duration_ms) {
    long long animation_end_ms = current_time_ms + duration_ms;
    if (scene == Scene::Look && animation_end_ms > scene_deadline_ms) {
        scene_deadline_ms = animation_end_ms;
    }
}
