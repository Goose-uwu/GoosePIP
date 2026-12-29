#include "renderer.hpp"

void PipRenderer::draw(Scene scene){
    switch (scene){
    case Scene::Look:
        cout << R"(+----------+
        |          |
        |          |
        |  O    O  |
        +----------+
        )";
        break;

    case Scene::Off:
        cout << R"(+----------+
        |          |
        |          |
        |          |
        +----------+
        )";
        break;

    default:
        break;
    }
}