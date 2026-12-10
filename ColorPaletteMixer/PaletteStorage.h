#pragma once

#include <raylib.h>

bool SavePalette(const Color(&palette)[5]);
bool LoadPalette(Color(&palette)[5]);