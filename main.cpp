#include "input.hpp"
#include "pip.hpp"

using std::cout;

int main() {
    Input input;
    Pip pip;

    string com;

    while (input.read_command(com) || com == "end") {
        if (com == "status"){
            if (pip.get_scene() == Scene::Off) {
                cout << pip.get_current_time_ms() << " мс — экран пустой\n";
            } else if (pip.get_scene() == Scene::Look) {
                cout << pip.get_current_time_ms() << " мс — экран Look\n";
            }
            
        } else if (com == "tap") {
            pip.tap();
        } else if (com == "wait") {
            long long elapsed_ms = 0;
            if (input.read_elapsed_ms(elapsed_ms)) {
                pip.advance_time(elapsed_ms);
            }
        } else if (com == "end")
            break;
    }

    return 0;
}
