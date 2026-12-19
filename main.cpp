#define _USE_MATH_DEFINES
#include <iostream>
#include <cmath>
#include <iomanip>
#include <cstdint>
#include <format>
#include <exception>

uint32_t floatToFix16_16(float value);


uint32_t floatToFix16_16(float value)
{
    int32_t fixed = static_cast<int32_t>(
        std::round(value * 65536.0f)
    );

    return static_cast<uint32_t>(fixed);
}

int main(int argc, char*argv[])
{
    for (auto arg = 1; arg < argc; ++arg) {

        std::size_t pos{};
        float value = std::stof(argv[arg], &pos);
        uint32_t hex = floatToFix16_16(value);

        auto l = hex & 0xFFFF;
        auto h = (hex >> 16) & 0xFFFF;
        
        std::cout <<
            std::format("    .word ${:04X}, ${:04X}    ; {}\n", l, h, value);
    }

    return 0;
}
