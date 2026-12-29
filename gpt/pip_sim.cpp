#include <algorithm>
#include <array>
#include <iostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>

enum class Mode { clip, normal };
enum class Scene { dark, face, look, boot, bow, pong, juggle };
using Millis = long long;

class Pet {
public:
    void tap() {
        ++tapCount;
        tapDeadline = now + tapWindow;
        if (tapCount == 3) {
            tapCount = 0;
            brightnessIndex = (brightnessIndex + 1) % brightnessLevels.size();
            if (scene == Scene::dark) {
                show(Scene::face);
            }
        }
    }

    void advance(Millis elapsed)
    {
        const auto end = now + elapsed;
        while (true) {
            auto next = end + 1;
            if (tapCount != 0) next = std::min(next, tapDeadline);
            if (sceneEnds > now) next = std::min(next, sceneEnds);
            if (canPlayAutomatically()) next = std::min(next, nextAuto);
            if (next > end) break;

            now = next;
            if (tapCount != 0 && now == tapDeadline) {
                if (tapCount == 2) show(Scene::look);
                tapCount = 0;
            }
            if (now == sceneEnds) rest();
            if (canPlayAutomatically() && now >= nextAuto) playAutomatic();
        }
        now = end;
    }

    void setMode(Mode value)
    {
        mode = value;
        remainingAnimations.clear();
        tapCount = 0;
        rest();
    }

    void setNight(bool value)
    {
        night = value;
        tapCount = 0;
        rest();
    }

    void setCharge(int value)
    {
        const bool wasLow = lowCharge;
        charge = value;
        if (charge <= 10) lowCharge = true;
        if (charge >= 12) lowCharge = false;
        if (lowCharge != wasLow) scheduleAutomatic();
    }

    void print() const
    {
        constexpr std::array scenes{"dark", "face", "look", "boot", "bow", "pong", "juggle"};
        std::cout << "t=" << now << "ms | " << (mode == Mode::clip ? "clip" : "normal")
                  << " | " << (night ? "night" : "day")
                  << " | " << scenes[static_cast<int>(scene)]
                  << " | brightness " << brightnessLevels[brightnessIndex] << '%'
                  << " | battery " << charge << '%';
        if (lowCharge && scene != Scene::dark) std::cout << " | [__]";
        std::cout << '\n';
    }

private:
    static constexpr Millis tapWindow = 300;
    static constexpr Millis displayTime = 10000;
    static constexpr std::array brightnessLevels{10, 30, 80, 100};

    Mode mode = Mode::clip;
    Scene scene = Scene::dark;
    Millis now = 0;
    Millis tapDeadline = 0;
    Millis sceneEnds = -1;
    int tapCount = 0;
    std::size_t brightnessIndex = 0;
    int charge = 100;
    bool night = false;
    bool lowCharge = false;
    std::mt19937 random{std::random_device{}()};
    Millis nextAuto = automaticDelay();
    std::vector<Scene> remainingAnimations;

    Millis automaticDelay()
    {
        // Three usual intervals and one occasional long interval.
        constexpr std::array clipMinutes{5, 6, 7, 10};
        return mode == Mode::clip
            ? 60000LL * clipMinutes[std::uniform_int_distribution<int>{0, 3}(random)]
            : 60000LL;
    }

    void scheduleAutomatic() { nextAuto = now + automaticDelay(); }

    bool canPlayAutomatically() const
    {
        const bool resting = scene == Scene::dark || (scene == Scene::face && sceneEnds < 0);
        return resting && !night && !(mode == Mode::clip && lowCharge);
    }

    void show(Scene value)
    {
        scene = value;
        // This is the simulated visible period, including time to interact.
        sceneEnds = now + displayTime;
    }

    void rest()
    {
        scene = mode == Mode::clip || night ? Scene::dark : Scene::face;
        sceneEnds = -1;
        scheduleAutomatic();
    }

    void playAutomatic()
    {
        if (remainingAnimations.empty()) {
            remainingAnimations = mode == Mode::clip
                ? std::vector{Scene::look, Scene::boot, Scene::bow}
                : std::vector{Scene::look, Scene::pong, Scene::juggle};
            std::shuffle(remainingAnimations.begin(), remainingAnimations.end(), random);
        }
        show(remainingAnimations.back());
        remainingAnimations.pop_back();
    }
};

int main()
{
    Pet pet;
    std::cout << "Commands: tap, double, triple, wait MS, charge 0..100, "
                 "clip, normal, night, day, status, quit\n";
    pet.print();

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        input >> command;
        if (command == "quit") break;
        if (command == "tap") {
            pet.tap();
        } else if (command == "double" || command == "triple") {
            const int taps = command == "double" ? 2 : 3;
            for (int i = 0; i < taps; ++i) {
                if (i > 0) pet.advance(100);
                pet.tap();
            }
            pet.advance(300);
        } else if (command == "wait") {
            Millis elapsed;
            if (!(input >> elapsed) || elapsed < 0 || elapsed > 86400000) {
                std::cout << "Enter a delay from 0 to 86400000 ms.\n";
                continue;
            }
            pet.advance(elapsed);
        } else if (command == "charge") {
            int charge;
            if (!(input >> charge) || charge < 0 || charge > 100) {
                std::cout << "Enter a charge from 0 to 100.\n";
                continue;
            }
            pet.setCharge(charge);
        } else if (command == "clip" || command == "normal") {
            pet.setMode(command == "clip" ? Mode::clip : Mode::normal);
        } else if (command == "night" || command == "day") {
            pet.setNight(command == "night");
        } else if (command != "status") {
            std::cout << "Unknown command.\n";
            continue;
        }
        pet.print();
    }
}
