#include "ColorMixing.h"

#include <cstdio>

namespace
{
    // "~~~" means "rounding" :)
    // Mixes one channel (0..255) using integer math [你为什么要翻译这个]
    // result=(a * p + b * (100 - p)) / 100, ~~~ to the nearest integer
    // Adding 50 before dividing by 100 gives ~~~ to nearest (halves go up)
    unsigned char MixChannel(unsigned char a, unsigned char b, int firstPercent)
    {
        int value = (a * firstPercent + b * (100 - firstPercent) + 50) / 100;
        return static_cast<unsigned char>(value);
    }
}

Color MixColors(Color first, Color second, int firstPercent)
{
    // Safety: keep the percentage inside 0..100 so channels stay in 0..255.
    if (firstPercent < 0)   firstPercent = 0;
    if (firstPercent > 100) firstPercent = 100;

    Color result;
    result.r = MixChannel(first.r, second.r, firstPercent);
    result.g = MixChannel(first.g, second.g, firstPercent);
    result.b = MixChannel(first.b, second.b, firstPercent);
    result.a = 255;
    return result;
}

std::string ColorToHex(Color color)
{
    // "#" + 6 hex digits + terminating '\0' = 8 chars.
    char buffer[8];
    std::snprintf(buffer, sizeof(buffer), "#%02X%02X%02X",
        static_cast<unsigned int>(color.r),
        static_cast<unsigned int>(color.g),
        static_cast<unsigned int>(color.b));
    return std::string(buffer);
}
