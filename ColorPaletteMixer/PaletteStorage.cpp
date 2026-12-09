#include "PaletteStorage.h"

#include <fstream>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

static const char* const kPaletteFile = "palettes.json";

static bool ReadChannel(const json& color, const char* key, unsigned char& out)
{
    auto it = color.find(key);
    if (it == color.end())
        return false;

    if (it->is_number_unsigned())
    {
        unsigned long long v = it->get<unsigned long long>();
        if (v > 255)
            return false;
        out = static_cast<unsigned char>(v);
        return true;
    }

    if (it->is_number_integer())
    {
        long long v = it->get<long long>();
        if (v < 0 || v > 255)
            return false;
        out = static_cast<unsigned char>(v);
        return true;
    }

    return false;
}

bool SavePalette(const Color(&palette)[5])
{
    try
    {
        json data;
        data["colors"] = json::array();
        for (const Color& c : palette)
        {
            data["colors"].push_back({
                { "r", static_cast<int>(c.r) },
                { "g", static_cast<int>(c.g) },
                { "b", static_cast<int>(c.b) }
                });
        }

        std::ofstream out(kPaletteFile, std::ios::trunc);
        if (!out.is_open())
            return false;

        out << data.dump(2);
        out.flush();
        return out.good();
    }
    catch (...)
    {
        return false;
    }
}

bool LoadPalette(Color(&palette)[5])
{
    try
    {
        std::ifstream in(kPaletteFile);
        if (!in.is_open())
            return false;

        json data = json::parse(in, nullptr, false);
        if (data.is_discarded() || !data.is_object())
            return false;

        auto colorsIt = data.find("colors");
        if (colorsIt == data.end() || !colorsIt->is_array() || colorsIt->size() != 5)
            return false;

        Color temp[5];
        for (size_t i = 0; i < 5; ++i)
        {
            const json& item = (*colorsIt)[i];
            if (!item.is_object())
                return false;

            if (!ReadChannel(item, "r", temp[i].r) ||
                !ReadChannel(item, "g", temp[i].g) ||
                !ReadChannel(item, "b", temp[i].b))
                return false;

            temp[i].a = 255;
        }

        for (size_t i = 0; i < 5; ++i)
            palette[i] = temp[i];

        return true;
    }
    catch (...)
    {
        return false;
    }
}