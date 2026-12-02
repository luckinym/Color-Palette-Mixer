#pragma once

#include <raylib.h>
#include <string>

// Mixes 2 colors channel by channel (separately)
// firstPercent is the share of the first color (25 50 75)
// e.g. 25 -> 25% of "first" + 75% of "second"
// Each result is ~~~ to the nearest integer; alpha is always 255
Color MixColors(Color first, Color second, int firstPercent);

// Converts a color to a HEX string in the format #RRGGBB (uppercase letters).
// Example: RGB (0, 10, 5) -> "#000A05".
std::string ColorToHex(Color color);