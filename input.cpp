#include "input.hpp"

bool Input::read_command(string& command){
    bool err = false;
    if (!(cin >> command))
        err = true;
    return !err;
};

bool Input::read_elapsed_ms(long long& elapsed_ms){
    bool err = false;
    if (!(cin >> elapsed_ms) || elapsed_ms < 0)
        err = true;
    return !err;
};