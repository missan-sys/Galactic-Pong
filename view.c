#include "view.h"
#include <math.h>
#include <stdio.h>

// Constants for better maintainability
#define TITLE_POSITION_X 550
#define TITLE_POSITION_Y 150
#define SUBTITLE_POSITION_Y 450
#define MENU_OPTION_START_Y 600
#define MENU_OPTION_SPACING 100
#define PULSE_SPEED 2.0f
#define NEON_GLOW_OFFSET 2

// Helper function for drawing text with glow effect
static void DrawTextWithGlow(Font font, const char* text, Vector2 position, float fontSize,
                           float spacing, Color mainColor, Color glowColor) {
    DrawTextEx(font, text, (Vector2){position.x + NEON_GLOW_OFFSET, position.y + NEON_GLOW_OFFSET},
              fontSize, spacing, glowColor);
    DrawTextEx(font, text, position, fontSize, spacing, mainColor);
}

// Helper function for pulsing effect
static float GetPulseFactor(float speed) {
    return sinf(GetTime() * speed) * 0.1f + 0.9f;
}

void DrawTitleScreen(const Texture2D* bgTexture) {
    // Fond avec d�grad� spatial
    ClearBackground(COLOR_DEEP_SPACE);
    DrawTexture(*bgTexture, 0, 0, WHITE);

    // Titre avec effet n�on am�lior�
    DrawTextWithGlow(GetFontDefault(), "GALACTIC PONG",
                    (Vector2){TITLE_POSITION_X, TITLE_POSITION_Y},
                    120, 5,
                    COLOR_NEON_BLUE,
                    COLOR_COSMIC_PURPLE);

    // Sous-titre
    DrawTextEx(GetFontDefault(), "UNIVERSITE ABDERAHMANE MIRA",
              (Vector2){650, SUBTITLE_POSITION_Y}, 30, 2,
              ColorAlpha(COLOR_STARLIGHT, 0.8f));

    // Options du menu avec effets CSS
    const char* menuOptions[] = {
        "> PRESS ENTER TO PLAY <",
        "> PRESS H FOR HOW TO PLAY <",
        "> PRESS ESC TO QUIT <"
    };

    Color menuColors[] = {
        COLOR_NEON_BLUE,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.8f),
        COLOR_SUPERNOVA
    };

    for (int i = 0; i < 3; i++) {
        float pulse = 1.0f + sinf(GetTime() * 3.0f) * 0.1f;
        DrawTextEx(GetFontDefault(), menuOptions[i],
                 (Vector2){700, MENU_OPTION_START_Y + i * MENU_OPTION_SPACING},
                 40 * pulse, 2,
                 ColorAlpha(menuColors[i], pulse * 0.5f + 0.5f));
    }
}

void DrawHowToPlayScreen(const Texture2D* bgTexture) {
    ClearBackground(BLACK);
    DrawTexture(*bgTexture, 0, 0, WHITE);

    // Title
    DrawTextWithGlow(GetFontDefault(), "GALACTIC COMMANDS",
                    (Vector2){550, 150}, 80, 3,
                    (Color){100, 255, 255, 255},
                    (Color){50, 150, 150, 150});

    // Instructions
    const char* instructions[] = {
        "PLAYER 1: [W/S] TO MOVE",
        "PLAYER 2: [A/Q] TO MOVE",
        "[P] TOGGLE MUSIC",
        "[G] PAUSE GAME"
    };

    Color instructionColors[] = {
        (Color){0, 255, 100, 255},
        (Color){255, 150, 0, 255},
        (Color){150, 0, 255, 255},
        (Color){255, 255, 0, 255}
    };

    for (int i = 0; i < 4; i++) {
        DrawTextEx(GetFontDefault(), instructions[i],
                 (Vector2){700, 350 + i * 100},
                 40, 2, instructionColors[i]);
    }

    // Back button
    DrawTextEx(GetFontDefault(), "> PRESS B TO RETURN <",
              (Vector2){700, 800}, 50, 3,
              (Color){255, 50, 150, 255});
}

void DrawModeSelectionScreen(const Texture2D* bgTexture) {
    ClearBackground(BLACK);
    DrawTexture(*bgTexture, 0, 0, WHITE);

    // Title with outline
    DrawTextWithGlow(GetFontDefault(), "SELECT BATTLE MODE",
                    (Vector2){450, 150}, 80, 3,
                    (Color){255, 255, 255, 255},
                    (Color){0, 150, 255, 150});

    // Mode options
    const char* modes[] = {
        "[1] SOLO MISSION",
        "[2] MULTIPLAYER COMBAT"
    };

    Color modeColors[] = {
        (Color){0, 255, 200, 255},
        (Color){255, 100, 0, 255}
    };

    for (int i = 0; i < 2; i++) {
        DrawTextEx(GetFontDefault(), modes[i],
                 (Vector2){700, 400 + i * 100},
                 50, 2, modeColors[i]);
    }

    // Animated back option
    float pulse = GetPulseFactor(3.0f);
    DrawTextEx(GetFontDefault(), "[B] BACK TO MAINFRAME",
              (Vector2){700, 700}, 40 * pulse, 2,
              ColorAlpha((Color){255, 50, 150, 255}, pulse));
}

void DrawLevelSelectionScreen(GameScreen currentScreen, const Texture2D* bgTexture) {
    ClearBackground(BLACK);
    DrawTexture(*bgTexture, 0, 0, WHITE);

    // Title
    DrawTextWithGlow(GetFontDefault(), "SELECT DIFFICULTY LEVEL",
                    (Vector2){350, 150}, 80, 3,
                    (Color){255, 255, 255, 255},
                    (Color){0, 150, 255, 150});

    // Difficulty levels
    const char* difficulties[] = {
        "[1] TRAINING MODE (EASY)",
        "[2] COMBAT MODE (MEDIUM)",
        "[3] ELITE MODE (HARD)"
    };

    Color baseColors[] = {
        (Color){0, 255, 100, 255},
        (Color){255, 200, 0, 255},
        (Color){255, 50, 50, 255}
    };

    Color inactiveColor = (Color){100, 100, 100, 200};

    for (int i = 0; i < 3; i++) {
        Color currentColor;
        switch(currentScreen) {
            case NIVEAUF: currentColor = (i == 0) ? baseColors[0] : inactiveColor; break;
            case NIVEAUM: currentColor = (i == 1) ? baseColors[1] : inactiveColor; break;
            case NIVEAUD: currentColor = (i == 2) ? baseColors[2] : inactiveColor; break;
            default: currentColor = inactiveColor;
        }

        DrawTextEx(GetFontDefault(), difficulties[i],
                 (Vector2){700, 400 + i * 100},
                 50, 2, currentColor);
    }

    // Back option
    float pulse = GetPulseFactor(3.0f);
    DrawTextEx(GetFontDefault(), "[B] RETURN TO MODE SELECT",
              (Vector2){700, 800}, 40 * pulse, 2,
              ColorAlpha((Color){150, 150, 255, 255}, pulse));
}

void DrawPauseScreen(GameScreen currentScreen, const Texture2D* bgTexture,
                    const Texture2D* hTexture, const Texture2D* nTexture,
                    const Texture2D* gTexture) {
    // Dark overlay
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), (Color){0, 0, 0, 200});

    // Draw appropriate background dimmed
    switch(currentScreen) {
        case GAMEPLAYMUL: DrawTexture(*bgTexture, 0, 0, (Color){255, 255, 255, 100}); break;
        case GAMEPLAYF: DrawTexture(*hTexture, 0, 0, (Color){255, 255, 255, 100}); break;
        case GAMEPLAYM: DrawTexture(*nTexture, 0, 0, (Color){255, 255, 255, 100}); break;
        case GAMEPLAYD: DrawTexture(*gTexture, 0, 0, (Color){255, 255, 255, 100}); break;
        default: break;
    }

    // Glowing PAUSE text
    float glow = GetPulseFactor(5.0f);
    DrawTextEx(GetFontDefault(), "GAME PAUSED", (Vector2){400, 120}, 120, 5,
              ColorAlpha((Color){255, 100, 100, 255}, glow));

    // Menu options
    DrawTextEx(GetFontDefault(), "[C] CONTINUE BATTLE",
              (Vector2){120, 600}, 40, 2, (Color){100, 255, 100, 255});
    DrawTextEx(GetFontDefault(), "[B] ABORT MISSION",
              (Vector2){120, 700}, 40, 2, (Color){255, 100, 100, 255});

    // Scanning effect
    float scanPos = fmodf(GetTime() * 100, GetScreenHeight() + 200) - 100;
    DrawRectangle(0, scanPos, GetScreenWidth(), 20, (Color){0, 255, 255, 50});
}

void DrawEndScreen(GameScreen currentScreen, const Texture2D* mTexture) {
    ClearBackground(BLACK);
    DrawTexture(*mTexture, 0, 0, (Color){255, 255, 255, 150});

    // Victory/Defeat text
    float scale = 1.0f + sinf(GetTime()) * 0.05f;
    const char* resultText = (currentScreen == ENDWIN) ? "VICTORY ACHIEVED" : "MISSION FAILED";
    Color resultColor = (currentScreen == ENDWIN) ? (Color){0, 255, 100, 255} : (Color){255, 50, 50, 255};

    DrawTextEx(GetFontDefault(), resultText,
              (Vector2){650 + (currentScreen == ENDLOSE ? 50 : 0), 250},
              100 * scale, 5, resultColor);

    // Continue prompt
    float pulse = GetPulseFactor(3.0f);
    DrawTextEx(GetFontDefault(), "PRESS ENTER TO RETURN TO COMMAND CENTER",
              (Vector2){500, 600}, 40 * pulse, 2, ColorAlpha(WHITE, pulse));
}

void DrawCourtAndBorders(const GameState* state) {
    // Court borders
    DrawRectangle(state->screen.x, state->screen.y, state->screen.width, CALIBER,
    (Color){0, 150, 255, 150});
    DrawRectangle(0, 1020, state->screen.width, 50, (Color){0, 150, 255, 150});

    // Ligne centrale avec effet de pulsation CSS
    float pulse = 0.7f + sinf(GetTime() * 5.0f) * 0.3f;
    DrawRectangle((state->screen.width / 2) - 3, state->playableBorder.y, 6,
        state->playableBorder.height,
        ColorAlpha(COLOR_NEON_BLUE, pulse));

    // Side borders
    DrawRectangle(-10, state->playableBorder.y, CALIBER, state->playableBorder.height,
        (Color){100, 100, 255, 150});
    DrawRectangle(state->screen.width - 10, state->playableBorder.y, CALIBER,
        state->playableBorder.height, (Color){100, 100, 255, 150});
}

void DrawBallAndRackets(const GameState* state) {
    // Balle avec effet de tra�n�e cosmique
    for (int i = 0; i < 5; i++) {
        float alpha = 100 - i * 20;
        DrawCircleV(state->ball,
                   state->ballradius - i * 2,
                   (Color){255, 255, 255, alpha});
    }

    // Raquettes avec d�grad� CSS-like
    // Raquette gauche
    DrawRectangleGradientV(state->leftRacket.x, state->leftRacket.y,
                         state->leftRacket.width, state->leftRacket.height,
                         COLOR_NEON_BLUE,
                         COLOR_COSMIC_PURPLE);

    // Raquette droite (invers�e)
    DrawRectangleGradientV(state->rightRacket.x, state->rightRacket.y,
                         state->rightRacket.width, state->rightRacket.height,
                         COLOR_COSMIC_PURPLE,
                         COLOR_NEON_BLUE);
}

void DrawScore(const GameState* state) {
    // Score display
    char leftScore[3], rightScore[3];
    snprintf(leftScore, sizeof(leftScore), "%02d", state->leftScore);
    snprintf(rightScore, sizeof(rightScore), "%02d", state->rightScore);

    DrawTextEx(GetFontDefault(), leftScore,
              (Vector2){(state->screen.width / 2) - 150, 50}, 80, 3,
              (Color){0, 255, 200, 255});
    DrawTextEx(GetFontDefault(), rightScore,
              (Vector2){(state->screen.width / 2) + 100, 50}, 80, 3,
              (Color){255, 100, 0, 255});
}

void DrawObstacles(const GameState* state, GameScreen screen) {
    if (screen == GAMEPLAYM || screen == GAMEPLAYD) {
        // Central obstacle
        float pulse = GetPulseFactor(5.0f);
        DrawRectangle(state->OBC.x, state->OBC.y, state->OBC.width, state->OBC.height,
                    ColorAlpha((Color){255, 50, 100, 255}, pulse));
    }

    if (screen == GAMEPLAYD) {
        // Rotating top obstacle
        float rotation = GetTime() * 50;
        DrawRectanglePro((Rectangle){state->OBCT.x + state->OBCT.width / 2,
                                   state->OBCT.y + state->OBCT.height / 2,
                                   state->OBCT.width, state->OBCT.height},
                        (Vector2){state->OBCT.width / 2, state->OBCT.height / 2},
                        rotation, (Color){100, 255, 100, 200});
    }

    if (screen == GAMEPLAYM) {
        // Binary stars
        DrawCircle(1175, 900, 30, (Color){255, 100, 0, 200});
        DrawCircle(1175, 150, 30, (Color){0, 200, 255, 200});
    }
}

void DrawGameScreen(const GameState* state, GameScreen currentScreen,
                   const Texture2D* bgTexture, const Texture2D* hTexture,
                   const Texture2D* nTexture, const Texture2D* gTexture) {
    ClearBackground((Color){10, 5, 20, 255});

    // Draw appropriate background
    switch (currentScreen) {
        case GAMEPLAYF: DrawTexture(*hTexture, 0, 0, WHITE); break;
        case GAMEPLAYMUL: DrawTexture(*nTexture, 0, 0, WHITE); break;
        case GAMEPLAYD: DrawTexture(*gTexture, 0, 0, WHITE); break;
        case GAMEPLAYM: DrawTexture(*bgTexture, 0, 0, WHITE); break;
        default: break;
    }

    // Draw game elements
    DrawCourtAndBorders(state);
    DrawScore(state);
    DrawBallAndRackets(state);
    DrawObstacles(state, currentScreen);

    // FPS counter
    DrawTextEx(GetFontDefault(), TextFormat("FPS: %d", GetFPS()),
              (Vector2){20, 20}, 20, 1,
              (Color){0, 255, 255, 255});
}
