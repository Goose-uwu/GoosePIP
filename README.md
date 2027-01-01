# GoosePIP

Карманный питомец с двумя глазами на круглом экране. Логику и движения можно проверить на ПК в симуляторе LVGL. Целевая плата — Waveshare ESP32-S3-Touch-AMOLED-1.75C.

**Сейчас работает симулятор.** Дважды щёлкните по чёрному экрану с интервалом меньше 300 мс. После паузы в 300 мс Пип проснётся и осмотрится. Повторный двойной щелчок перезапускает осмотр. Через 10 секунд после последнего распознанного двойного нажатия Пип гасит экран.

[План версии 1.0](docs/releases.md) · [Полное техническое задание](docs/GoosePIP.md)

## Запуск на Ubuntu

Понадобятся Git, компиляторы C и C++17, Make, CMake от 3.16, Python 3 и SDL2. Для Ubuntu нужны пакеты `git`, `build-essential`, `cmake`, `python3` и `libsdl2-dev`.

```bash
git clone --recurse-submodules https://github.com/Goose-uwu/GoosePIP.git
cd GoosePIP
cmake -S lvgl-preview -B lvgl-preview/build
cmake --build lvgl-preview/build --target run -j 2
```

Для уже скачанного проекта без LVGL выполните `git submodule update --init --recursive` из корня перед сборкой. Отдельно устанавливать LVGL в систему не требуется.

Для показа на ноутбуке после сборки выполните `GOOSEPIP_DEMO=1 ./lvgl-preview/build/bin/lvgl_simulator`. В Ubuntu откроется окно GoosePIP с двукратным увеличением. Обычный запуск сохраняет исходный масштаб.

## Проверка логики

Из корня проекта выполните `make test`. Для этих проверок достаточно Make и компилятора C++17. Окно не открывается. Тесты передают время в миллисекундах напрямую и проверяют границы двойного нажатия, повторный запуск и выключение экрана.

## Где что лежит

- [Pip](lvgl-preview/src/pip.cpp) решает, когда проснуться и когда погасить экран.
- [Симулятор](lvgl-preview/src/main.cpp) передаёт Пипу время и касания.
- [PipRenderer](lvgl-preview/src/pip_renderer.cpp) управляет двумя глазами. [Осмотр](lvgl-preview/src/pip_look_around.cpp) описан последовательностью поз.
- [Eye](lvgl-preview/src/eye.cpp) отвечает за геометрию, форму и цвет одного глаза.
- [Тесты](tests/pip_test.cpp) показывают поведение на конкретных временных отметках.

Для графической части использованы [шаблон симулятора](lvgl-preview/licence.txt) и [LVGL](https://github.com/lvgl/lvgl), оба распространяются по лицензии MIT. Для собственного кода GoosePIP отдельная лицензия пока не выбрана.
