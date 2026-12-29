#include <array>
#include <iostream>

namespace {
constexpr int size = 64;
constexpr int threshold = 80;
constexpr int brailleBase = 0x2800;

// Unicode Braille dot ordering, indexed by row and column.
constexpr int dotBits[4][2] = {{0, 3}, {1, 4}, {2, 5}, {6, 7}};
}

int main()
{
    // Input is a 64 × 64 raster of unsigned 8-bit grayscale samples.
    std::array<unsigned char, size * size> pixels{};
    if (!std::cin.read(reinterpret_cast<char*>(pixels.data()), pixels.size())) {
        std::cerr << "Expected a 64 x 64 grayscale raster on stdin.\n";
        return 1;
    }

    for (int y = 0; y < size; y += 4) {
        for (int x = 0; x < size; x += 2) {
            int mask = 0;
            for (int row = 0; row < 4; ++row) {
                for (int column = 0; column < 2; ++column) {
                    if (pixels[(y + row) * size + x + column] >= threshold) {
                        mask |= 1 << dotBits[row][column];
                    }
                }
            }

            const int codePoint = brailleBase + mask;
            const char utf8[] = {
                static_cast<char>(0xE0 | (codePoint >> 12)),
                static_cast<char>(0x80 | ((codePoint >> 6) & 0x3F)),
                static_cast<char>(0x80 | (codePoint & 0x3F))
            };
            std::cout.write(utf8, sizeof(utf8));
        }
        std::cout.put('\n');
    }

    return std::cout ? 0 : 1;
}
