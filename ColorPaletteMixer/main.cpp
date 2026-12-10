
#include <raylib.h>
#include "ColorMixing.h"
#include "RandomPalette.h"
#include "PaletteStorage.h"

void DrawButton(Rectangle button, const char* label, Vector2 mouse,
    bool selected = false)
{
    bool hovered = CheckCollisionPointRec(mouse, button);
    Color background = LIGHTGRAY;

    if (selected)
        background = PURPLE;
    else if (hovered)
        background = SKYBLUE;

    DrawRectangleRec(button, background);

    int fontSize = 18;
    int textX = static_cast<int>(button.x + (button.width - MeasureText(label, fontSize)) / 2);
    int textY = static_cast<int>(button.y + (button.height - fontSize) / 2);

    DrawText(label, textX, textY, fontSize, selected ? WHITE : DARKGRAY);
}

void DrawColorCard(Rectangle box, const char* label, Color color,
    bool hasColor)
{
    int x = static_cast<int>(box.x);
    int y = static_cast<int>(box.y);
    int bottom = static_cast<int>(box.y + box.height);

    DrawText(label, x, y - 27, 20, DARKGRAY);
    DrawRectangleRec(box, hasColor ? color : LIGHTGRAY);

    if (hasColor)
    {
        DrawText(TextFormat("RGB %d, %d, %d", color.r, color.g, color.b),
            x, bottom + 8, 16, DARKGRAY);

        DrawText(TextFormat("HEX %s", ColorToHex(color).c_str()),
            x, bottom + 28, 16, DARKGRAY);
    }
    else
    {
        DrawText("RGB --", x, bottom + 8, 16, DARKGRAY);
        DrawText("HEX --", x, bottom + 28, 16, DARKGRAY);
    }
}

int main()
{
    InitWindow(800, 700, "Color Palette Mixer");
    SetTargetFPS(60);

    Color selectedColors[2] = { RED, BLUE };

    Rectangle colorBoxes[2] = {
        {30, 110, 145, 110},
        {200, 110, 145, 110}
    };

    int activeColor = 0;

    Color availableColors[] = {
        RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE
    };

    Rectangle ratioButtons[3] = {
        {30, 390, 100, 40},
        {145, 390, 100, 40},
        {260, 390, 100, 40}
    };

    const char* ratioLabels[] = { "25 / 75", "50 / 50", "75 / 25" };
    int firstPercents[] = { 25, 50, 75 };
    int selectedRatio = 1;

    Rectangle mixButton = { 375, 390, 145, 40 };
    Rectangle randomButton = { 30, 600, 165, 40 };
    Rectangle saveButton = { 210, 600, 145, 40 };
    Rectangle loadButton = { 370, 600, 145, 40 };

    Color resultColor = LIGHTGRAY;
    bool hasResult = false;

    Color palette[5] = {};
    bool hasPalette = false;

    const char* status = "";

    while (!WindowShouldClose())
    {
        Vector2 mouse = GetMousePosition();

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            for (int i = 0; i < 2; i++)
            {
                if (CheckCollisionPointRec(mouse, colorBoxes[i]))
                    activeColor = i;
            }

            for (int i = 0; i < 6; i++)
            {
                Rectangle swatch = { 30.0f + i * 64, 310, 52, 40 };

                if (CheckCollisionPointRec(mouse, swatch))
                    selectedColors[activeColor] = availableColors[i];
            }

            for (int i = 0; i < 3; i++)
            {
                if (CheckCollisionPointRec(mouse, ratioButtons[i]))
                    selectedRatio = i;
            }

            if (CheckCollisionPointRec(mouse, mixButton))
            {
                resultColor = MixColors(
                    selectedColors[0],
                    selectedColors[1],
                    firstPercents[selectedRatio]
                );

                hasResult = true;
                status = "Colors mixed successfully!";
            }
            else if (CheckCollisionPointRec(mouse, randomButton))
            {
                GenerateRandomPalette(palette);
                hasPalette = true;
                status = "New palette generated!";
            }
            else if (CheckCollisionPointRec(mouse, saveButton))
            {
                if (!hasPalette)
                    status = "Generate a palette first!";
                else if (SavePalette(palette))
                    status = "Palette saved successfully!";
                else
                    status = "Error saving palette!";
            }
            else if (CheckCollisionPointRec(mouse, loadButton))
            {
                if (LoadPalette(palette))
                {
                    hasPalette = true;
                    status = "Palette loaded successfully!";
                }
                else
                {
                    status = "Could not load palette!";
                }
            }
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Color Palette Mixer", 30, 26, 32, DARKGRAY);

        DrawColorCard(colorBoxes[0], "Color 1", selectedColors[0], true);
        DrawColorCard(colorBoxes[1], "Color 2", selectedColors[1], true);
        DrawColorCard({ 370, 110, 145, 110 }, "Result", resultColor, hasResult);

        DrawRectangleLinesEx(colorBoxes[activeColor], 3, BLACK);

        DrawText("Choose a color", 30, 282, 20, DARKGRAY);

        for (int i = 0; i < 6; i++)
        {
            Rectangle swatch = { 30.0f + i * 64, 310, 52, 40 };
            DrawRectangleRec(swatch, availableColors[i]);
        }

        DrawText("Mix ratio", 30, 364, 20, DARKGRAY);

        for (int i = 0; i < 3; i++)
            DrawButton(ratioButtons[i], ratioLabels[i], mouse, i == selectedRatio);

        DrawButton(mixButton, "Mix Colors", mouse);

        DrawText("Palette", 30, 451, 20, DARKGRAY);

        for (int i = 0; i < 5; i++)
        {
            int x = 30 + i * 148;

            DrawRectangle(x, 480, 135, 60,
                hasPalette ? palette[i] : LIGHTGRAY);

            if (hasPalette)
            {
                DrawText(TextFormat("RGB %d, %d, %d",
                    palette[i].r, palette[i].g, palette[i].b),
                    x, 548, 14, DARKGRAY);

                DrawText(ColorToHex(palette[i]).c_str(),
                    x, 568, 16, DARKGRAY);
            }
        }

        DrawButton(randomButton, "Random Palette", mouse);
        DrawButton(saveButton, "Save Palette", mouse);
        DrawButton(loadButton, "Load Palette", mouse);

        DrawText(status, 30, 660, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
