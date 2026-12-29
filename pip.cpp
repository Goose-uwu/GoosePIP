// #include <iostream>
// using std::cin;
// using std::cout;

// #include <string>
// using std::string;

// int main()
// {
//     string com;
//     cin >> com;

//     return 0;
// }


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

bool Pip::advance_time(long long elapsed_ms){
    bool double_tap = false;

    current_time_ms+=elapsed_ms;
    if (tap_count > 0 && current_time_ms >= tap_deadline_ms) {
        if (tap_count == 2) {
            scene = Scene::Look;
            scene_deadline_ms = tap_deadline_ms + 10000;
            double_tap = true;
        }
        tap_count = 0;
    }

    if (scene == Scene::Look && current_time_ms >= scene_deadline_ms) {
        scene = Scene::Off;
    }
    
    return double_tap;
};