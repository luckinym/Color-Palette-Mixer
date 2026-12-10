#include <raylib.h>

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
    const char* hex, bool hasColor)
{
    int x = static_cast<int>(box.x);
    int y = static_cast<int>(box.y);
    int bottom = static_cast<int>(box.y + box.height);

    DrawText(label, x, y - 27, 20, DARKGRAY);
    DrawRectangleRec(box, hasColor ? color : LIGHTGRAY);

    const char* rgb = hasColor ? TextFormat("RGB %d, %d, %d", color.r, color.g, color.b)
        : "RGB --";

    DrawText(rgb, x, bottom + 8, 16, DARKGRAY);
    DrawText(TextFormat("HEX %s", hex), x, bottom + 28, 16, DARKGRAY);
}

int main()
{
    InitWindow(800, 660, "Color Palette Mixer");
    SetTargetFPS(60);

    Color selectedColors[2] = { RED, BLUE };
    Rectangle colorBoxes[2] = {
        {30, 110, 145, 110},
        {200, 110, 145, 110}
    };
    int activeColor = 0;

    Color availableColors[] = { RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE };

    Rectangle ratioButtons[3] = {
        {30, 390, 100, 40},
        {145, 390, 100, 40},
        {260, 390, 100, 40}
    };
    const char* ratioLabels[] = { "25 / 75", "50 / 50", "75 / 25" };
    int selectedRatio = 1;

    Rectangle mixButton = { 375, 390, 145, 40 };
    Rectangle randomButton = { 30, 560, 165, 40 };
    Rectangle saveButton = { 210, 560, 145, 40 };
    Rectangle loadButton = { 370, 560, 145, 40 };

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
                status = "Mix Colors: waiting for the mixing module.";
            else if (CheckCollisionPointRec(mouse, randomButton))
                status = "Random Palette: waiting for the generator.";
            else if (CheckCollisionPointRec(mouse, saveButton))
                status = "Save Palette: waiting for the save function.";
            else if (CheckCollisionPointRec(mouse, loadButton))
                status = "Load Palette: waiting for the load function.";
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawText("Color Palette Mixer", 30, 26, 32, DARKGRAY);

        DrawColorCard(colorBoxes[0], "Color 1", selectedColors[0], "--", true);
        DrawColorCard(colorBoxes[1], "Color 2", selectedColors[1], "--", true);
        DrawColorCard({ 370, 110, 145, 110 }, "Result", resultColor, "--", hasResult);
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
            Rectangle swatch = { 30.0f + i * 100, 480, 88, 60 };
            DrawRectangleRec(swatch, hasPalette ? palette[i] : LIGHTGRAY);
        }

        DrawButton(randomButton, "Random Palette", mouse);
        DrawButton(saveButton, "Save Palette", mouse);
        DrawButton(loadButton, "Load Palette", mouse);
        DrawText(status, 30, 620, 18, DARKGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}