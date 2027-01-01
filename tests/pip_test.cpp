#include "pip.hpp"
#include <cassert>
#include <iostream>

using std::cout;

static void double_tap(Pip& pip) {
    pip.tap();
    pip.advance_time(100);
    pip.tap();
}

int main() {
    {
        Pip pip;
        assert(pip.get_scene() == Scene::Off);
        pip.tap();
        assert(!pip.advance_time(300));
        pip.tap();
        assert(!pip.advance_time(300));
        assert(pip.get_scene() == Scene::Off);
    }

    {
        Pip pip;
        double_tap(pip);
        assert(!pip.advance_time(299));
        assert(pip.get_scene() == Scene::Off);
        assert(pip.advance_time(1));
        assert(pip.get_current_time_ms() == 400);
        assert(pip.get_scene() == Scene::Look);
        assert(!pip.advance_time(9999));
        assert(pip.get_scene() == Scene::Look);
        assert(!pip.advance_time(1));
        assert(pip.get_scene() == Scene::Off);
    }

    {
        Pip pip;
        double_tap(pip);
        pip.advance_time(100);
        pip.tap();
        assert(!pip.advance_time(300));
        assert(pip.get_scene() == Scene::Off);
        pip.advance_time(100);
        double_tap(pip);
        assert(pip.advance_time(300));
        assert(pip.get_scene() == Scene::Look);
    }

    {
        Pip pip;
        double_tap(pip);
        assert(pip.advance_time(300));
        pip.advance_time(1000);
        double_tap(pip);
        assert(pip.advance_time(300));
        pip.advance_time(8600); // Первый срок выключения уже наступил.
        assert(pip.get_scene() == Scene::Look);
        pip.advance_time(1400);
        assert(pip.get_scene() == Scene::Off);
    }

    {
        Pip pip;
        double_tap(pip);
        pip.advance_time(10900);
        assert(pip.get_current_time_ms() == 11000);
        assert(pip.get_scene() == Scene::Off);
    }

    cout << "Pip: 5 сценариев пройдены\n";
}
