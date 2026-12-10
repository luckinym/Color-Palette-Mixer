#include "RandomPalette.h"

void GenerateRandomPalette(Color(&palette)[5]) {
    for (int i = 0; i < 5; ++i) {
        palette[i].r = static_cast<unsigned char>(GetRandomValue(0, 255));
        palette[i].g = static_cast<unsigned char>(GetRandomValue(0, 255));
        palette[i].b = static_cast<unsigned char>(GetRandomValue(0, 255));
        palette[i].a = 255;
    }
}