#pragma once

#include <iostream>
using std::cin; 

#include <string>
using std::string;


class Input {
// private:

public:
    bool read_command(string& command);
    bool read_elapsed_ms(long long& elapsed_ms);
};