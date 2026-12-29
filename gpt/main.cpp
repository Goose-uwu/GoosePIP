#include <iostream>

int main()
{
    // Coordinates refer to a 240 × 240 preview of the round display.
    constexpr int screenCenter = 120;
    constexpr int eyeCenterY = 134;
    constexpr int eyeWidth = 17;
    constexpr int eyeHeight = 43;
    constexpr int eyeOffset = 26;

    std::cout << R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="240" height="240" viewBox="0 0 240 240">
  <title>GoosePIP neutral face</title>
  <circle cx="120" cy="120" r="119" fill="#160C10"/>
  <path d="M54 96 Q52 78 60 65 Q70 62 87 76
           M186 96 Q188 78 180 65 Q170 62 153 76"
        fill="none" stroke="#9A737E" stroke-width="3" stroke-linecap="round"/>
  <g fill="#C8A0AA">
)svg";

    for (int centerX : {screenCenter - eyeOffset, screenCenter + eyeOffset}) {
        std::cout << "    <rect x=\"" << centerX - eyeWidth / 2.0
                  << "\" y=\"" << eyeCenterY - eyeHeight / 2.0
                  << "\" width=\"" << eyeWidth << "\" height=\"" << eyeHeight
                  << "\" rx=\"" << eyeWidth / 2.0 << "\"/>\n";
    }

    std::cout << R"svg(  </g>
  <path d="M120 47 L121.5 50.5 L125 52 L121.5 53.5 L120 57 L118.5 53.5 L115 52 L118.5 50.5 Z
           M120 191 L122 196 L127 198 L122 200 L120 205 L118 200 L113 198 L118 196 Z
           M79 194 L80 197 L83 198 L80 199 L79 202 L78 199 L75 198 L78 197 Z
           M161 194 L162 197 L165 198 L162 199 L161 202 L160 199 L157 198 L160 197 Z"
        fill="#A9818C"/>
</svg>
)svg";

    return std::cout ? 0 : 1;
}
