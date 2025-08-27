#include "raylib.h"

typedef enum {
    MENU,
    GAME,
    HIGHSCORES,
    SKINS,
    SKINS_WELTEN,
    SKINS_FLAPPYS,
    SCHWIERIGKEIT,
    EXIT
} GameState;

int main(void) {
    const int screenWidth = 800;
    const int screenHeight = 600;

    InitWindow(screenWidth, screenHeight, "Flappy Bird Menu Erweiterung");
    SetExitKey(KEY_NULL); // Disable default exit key (ESC)
    SetTargetFPS(60);

    Texture2D background = LoadTexture("background.png");
    Font fonttf = GetFontDefault();

    GameState currentState = MENU;
    int difficulty = 1; // 1 = Mittel als Standard

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // background formatieren
        DrawTexturePro(
            background,
            (Rectangle){ 0, 0, (float)background.width, (float)background.height },
            (Rectangle){ 0, 0, (float)screenWidth, (float)screenHeight },
            (Vector2){ 0, 0 }, 0.0f, WHITE
        );

        switch (currentState) {
            case MENU:
                DrawTextEx(fonttf, "Flappy Bird Menu", (Vector2){ 280, 40 }, 40, 2, DARKGRAY);
                DrawTextEx(fonttf, "1. Start the game", (Vector2){ 320, 120 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "2. Highscores", (Vector2){ 320, 160 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "3. Skins", (Vector2){ 320, 200 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "4. Difficulties", (Vector2){ 320, 240 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "5. Beenden", (Vector2){ 320, 280 }, 20, 2, BLACK);

                if (IsKeyPressed(KEY_ONE)) currentState = GAME;
                else if (IsKeyPressed(KEY_TWO)) currentState = HIGHSCORES;
                else if (IsKeyPressed(KEY_THREE)) currentState = SKINS;
                else if (IsKeyPressed(KEY_FOUR)) currentState = SCHWIERIGKEIT;
                else if (IsKeyPressed(KEY_FIVE)) currentState = EXIT;
                break;

            case SKINS:
                DrawTextEx(fonttf, "Skins", (Vector2){ 350, 100 }, 30, 2, DARKGRAY);
                DrawTextEx(fonttf, "1. Background - Worlds", (Vector2){ 320, 180 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "2. Flappys", (Vector2){ 320, 220 }, 20, 2, BLACK);
                DrawText("ESC = Back to Menu", 320, 400, 20, GRAY);

                if (IsKeyPressed(KEY_ONE)) currentState = SKINS_WELTEN;
                else if (IsKeyPressed(KEY_TWO)) currentState = SKINS_FLAPPYS;
                else if (IsKeyPressed(KEY_ESCAPE)) currentState = MENU;
                break;

            case SKINS_WELTEN:
                DrawTextEx(fonttf, "Skins - Backgrounds", (Vector2){ 300, 100 }, 30, 2, DARKGRAY);
                DrawText("Choose the Backround", 250, 200, 20, BLACK);
                DrawText("ESC = Back to Menu", 320, 400, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentState = SKINS;
                break;

            case SKINS_FLAPPYS:
                DrawTextEx(fonttf, "Skins - Flappys", (Vector2){ 300, 100 }, 30, 2, DARKGRAY);
                DrawText("Choose your Character", 200, 200, 20, BLACK);
                DrawText("ESC = Back to Menu", 320, 400, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentState = SKINS;
                break;

            case SCHWIERIGKEIT:
                DrawTextEx(fonttf, "Difficulties", (Vector2){ 250, 100 }, 30, 2, DARKGRAY);  // right Writing of Difficulties
                DrawTextEx(fonttf, "1. Easy", (Vector2){ 320, 180 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "2. Middle", (Vector2){ 320, 220 }, 20, 2, BLACK);
                DrawTextEx(fonttf, "3. Hard", (Vector2){ 320, 260 }, 20, 2, BLACK);
                DrawText("ESC = Back to Menu", 320, 400, 20, GRAY);

                if (IsKeyPressed(KEY_ONE)) { difficulty = 0; currentState = MENU; }
                else if (IsKeyPressed(KEY_TWO)) { difficulty = 1; currentState = MENU; }
                else if (IsKeyPressed(KEY_THREE)) { difficulty = 2; currentState = MENU; }
                else if (IsKeyPressed(KEY_ESCAPE)) currentState = MENU;
                break;

            case GAME:
                DrawText("Game Running", 320, 200, 20, BLACK);
                DrawText("ESC = Zurück", 320, 400, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentState = MENU;
                break;

            case HIGHSCORES:
                DrawText("Highscores", 320, 200, 20, BLACK);
                DrawText("ESC = Back to Menu", 320, 400, 20, GRAY);
                if (IsKeyPressed(KEY_ESCAPE)) currentState = MENU;
                break;

            case EXIT:
                CloseWindow();
                return 0;
        }

        EndDrawing();
    }

    UnloadTexture(background);
    CloseWindow();
    return 0;
}