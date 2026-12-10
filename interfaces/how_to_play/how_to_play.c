#include "how_to_play.h"
#include "colors.h"

#include <math.h>
#include <stddef.h>

// --------------------------------------------------
// TEXT HELPERS
// --------------------------------------------------

static void DrawCenteredText(const char *text, float y,
                             float fontSize, float spacing,
                             Color color)
{
    Font font = GetFontDefault();

    Vector2 size = MeasureTextEx(font, text, fontSize, spacing);

    DrawTextEx(font, text,
               (Vector2){
                   (GetScreenWidth() - size.x) / 2.0f,
                   y},
               fontSize, spacing, color);
}

// --------------------------------------------------
// HOLOGRAPHIC TRAINING BACKGROUND
// --------------------------------------------------

static void DrawTrainingAtmosphere(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    float time = (float)GetTime();

    // Deep space base
    DrawRectangleGradientV(
        0, 0, width, height,
        (Color){5, 13, 35, 255},
        (Color){2, 5, 18, 255});

    // Central blue holographic atmosphere
    for (int i = 0; i < 8; i++)
    {
        float radius = 170.0f + i * 48.0f;
        float alpha = 0.025f + 0.012f * sinf(time * 1.2f + i);

        DrawCircleGradient(
            (Vector2){width / 2, height / 2},
            radius,
            ColorAlpha(COLOR_INTERFACE_CYAN, alpha),
            (Color){5, 10, 25, 0});
    }

    // Side energy halos
    DrawCircleGradient(
        (Vector2){width * 0.08f, height * 0.48f},
        height * 0.48f,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.13f),
        (Color){5, 10, 25, 0});

    DrawCircleGradient(
        (Vector2){width * 0.92f, height * 0.48f},
        height * 0.48f,
        ColorAlpha(COLOR_INTERFACE_PURPLE, 0.12f),
        (Color){5, 10, 25, 0});
}

// --------------------------------------------------
// PERSPECTIVE HOLOGRAPHIC GRID
// --------------------------------------------------

static void DrawTrainingGrid(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float horizon = height * 0.53f;
    float time = (float)GetTime();

    Color gridColor = ColorAlpha(COLOR_INTERFACE_CYAN, 0.16f);

    // Horizontal perspective lines
    for (int i = 0; i < 18; i++)
    {
        float progress = (float)i / 17.0f;
        float y = horizon + progress * progress * height * 0.47f;

        float alpha = 0.05f + progress * 0.15f;

        DrawLineEx(
            (Vector2){0, y},
            (Vector2){(float)width, y},
            1.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, alpha));
    }

    // Vertical perspective lines
    for (int i = -12; i <= 12; i++)
    {
        float bottomX = width / 2.0f + i * width * 0.075f;

        DrawLineEx(
            (Vector2){width / 2.0f, horizon},
            (Vector2){bottomX, (float)height},
            1.0f,
            gridColor);
    }

    // Animated scanning line
    float scanPosition = fmodf(time * 65.0f, height * 0.47f);

    DrawLineEx(
        (Vector2){0, horizon + scanPosition},
        (Vector2){(float)width, horizon + scanPosition},
        2.0f,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.22f));
}

// --------------------------------------------------
// DECORATIVE HOLOGRAPHIC CIRCUITS
// --------------------------------------------------

static void DrawTrainingCircuits(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    for (int side = 0; side < 2; side++)
    {
        float direction = side == 0 ? 1.0f : -1.0f;
        float startX = side == 0 ? 25.0f : width - 25.0f;

        for (int i = 0; i < 6; i++)
        {
            float y = height * (0.20f + i * 0.105f);
            float length = 55.0f + (i % 3) * 25.0f;

            float pulse = 0.45f + 0.35f *
                                      sinf(time * 2.0f + i * 0.8f);

            Vector2 start = {startX, y};

            Vector2 middle = {
                startX + direction * length,
                y};

            Vector2 end = {
                startX + direction * length,
                y + 25.0f};

            Color circuitColor =
                ColorAlpha(COLOR_INTERFACE_CYAN, pulse);

            DrawLineEx(start, middle, 2.0f, circuitColor);
            DrawLineEx(middle, end, 2.0f, circuitColor);

            DrawCircleV(start, 3.0f, circuitColor);
            DrawCircleV(end, 4.0f, circuitColor);
        }
    }
}

// --------------------------------------------------
// FLOATING HOLOGRAPHIC PARTICLES
// --------------------------------------------------

static void DrawTrainingParticles(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    for (int i = 0; i < 45; i++)
    {
        float x = (float)((i * 137) % width);
        float baseY = (float)((i * 83) % height);

        float y = fmodf(
            baseY - time * (12.0f + i % 8),
            (float)height);

        if (y < 0)
            y += height;

        float pulse = 0.35f + 0.65f *
                                  sinf(time * 2.0f + i);

        float radius = (i % 5 == 0) ? 2.5f : 1.3f;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));
    }
}

// --------------------------------------------------
// COMPLETE TRAINING BACKGROUND
// --------------------------------------------------

static void DrawTrainingBackground(void)
{
    DrawTrainingAtmosphere();
    DrawTrainingGrid();
    DrawTrainingCircuits();
    DrawTrainingParticles();
}

// --------------------------------------------------
// HOLOGRAPHIC KEY
// --------------------------------------------------

static void DrawHolographicKey(Rectangle bounds,
                               const char *key,
                               Color accentColor,
                               float phase)
{
    float time = (float)GetTime();

    float glow = 0.75f +
                 0.25f * sinf(time * 2.5f + phase);

    // Outer glow
    DrawRectangleRounded(
        (Rectangle){
            bounds.x - 5,
            bounds.y - 5,
            bounds.width + 10,
            bounds.height + 10},
        0.18f, 8,
        ColorAlpha(accentColor, 20 + 20 * glow));

    // Key body
    DrawRectangleRounded(
        bounds, 0.18f, 8,
        COLOR_INTERFACE_KEY);

    // Inner highlight
    DrawRectangleRounded(
        (Rectangle){
            bounds.x + 4,
            bounds.y + 4,
            bounds.width - 8,
            bounds.height - 8},
        0.15f, 8,
        COLOR_INTERFACE_KEY_HIGHLIGHT);

    // Border
    DrawRectangleLinesEx(
        bounds, 2,
        ColorAlpha(accentColor, 170 + 85 * glow));

    // Key label
    Vector2 textSize = MeasureTextEx(
        GetFontDefault(), key, 31, 1);

    DrawTextEx(
        GetFontDefault(), key,
        (Vector2){
            bounds.x + (bounds.width - textSize.x) / 2,
            bounds.y + (bounds.height - textSize.y) / 2},
        31, 1, COLOR_PURE_WHITE);
}

// --------------------------------------------------
// PLAYER CONTROL CARD
// --------------------------------------------------

static void DrawPlayerCard(Rectangle bounds,
                           const char *playerLabel,
                           const char *playerTitle,
                           const char *description,
                           const char *firstKey,
                           const char *secondKey,
                           Color accentColor,
                           float phase)
{
    // Panel background
    DrawRectangleRounded(
        bounds, 0.045f, 12,
        COLOR_INTERFACE_PANEL);

    // Outer glow
    DrawRectangleRounded(
        (Rectangle){
            bounds.x - 3,
            bounds.y - 3,
            bounds.width + 6,
            bounds.height + 6},
        0.045f, 12,
        ColorAlpha(accentColor, 18));

    // Main panel
    DrawRectangleRounded(
        bounds, 0.045f, 12,
        COLOR_INTERFACE_PANEL);

    // Border
    DrawRectangleLinesEx(
        bounds, 2,
        ColorAlpha(accentColor, 180));

    // Header strip
    DrawRectangle(
        (int)bounds.x + 2,
        (int)bounds.y + 2,
        (int)bounds.width - 4,
        5,
        accentColor);

    // Player badge
    DrawRectangleRounded(
        (Rectangle){
            bounds.x + 25,
            bounds.y + 22,
            120,
            32},
        0.3f, 8,
        ColorAlpha(accentColor, 30));

    DrawTextEx(
        GetFontDefault(), playerLabel,
        (Vector2){bounds.x + 38, bounds.y + 29},
        16, 2, accentColor);

    // Player title
    DrawTextEx(
        GetFontDefault(), playerTitle,
        (Vector2){bounds.x + 25, bounds.y + 72},
        27, 2, COLOR_PURE_WHITE);

    // Description
    DrawTextEx(
        GetFontDefault(), description,
        (Vector2){bounds.x + 25, bounds.y + 112},
        17, 1, COLOR_STARLIGHT);

    // Keyboard keys
    float keyWidth = 65;
    float keyHeight = 65;
    float keyY = bounds.y + bounds.height - 88;

    float keyStartX = bounds.x + 25;

    DrawHolographicKey(
        (Rectangle){
            keyStartX, keyY,
            keyWidth, keyHeight},
        firstKey,
        accentColor,
        phase);

    DrawHolographicKey(
        (Rectangle){
            keyStartX + keyWidth + 15, keyY,
            keyWidth, keyHeight},
        secondKey,
        accentColor,
        phase + 1.0f);

    // Movement label
    DrawTextEx(
        GetFontDefault(), "MOVEMENT KEYS",
        (Vector2){
            keyStartX + 2 * keyWidth + 35,
            keyY + 23},
        16, 1,
        ColorAlpha(accentColor, 220));

    // Decorative corner
    DrawRectangle(
        (int)(bounds.x + bounds.width - 55),
        (int)(bounds.y + bounds.height - 8),
        35, 3, accentColor);
}

// --------------------------------------------------
// SYSTEM CONTROL CARD
// --------------------------------------------------

static void DrawSystemControl(Rectangle bounds,
                              const char *key,
                              const char *label,
                              const char *description,
                              Color accentColor,
                              float phase)
{
    DrawRectangleRounded(
        bounds, 0.15f, 10,
        COLOR_INTERFACE_PANEL_LIGHT);

    DrawRectangleLinesEx(
        bounds, 2,
        ColorAlpha(accentColor, 140));

    DrawHolographicKey(
        (Rectangle){
            bounds.x + 18,
            bounds.y + 20,
            65,
            65},
        key,
        accentColor,
        phase);

    DrawTextEx(
        GetFontDefault(), label,
        (Vector2){bounds.x + 105, bounds.y + 22},
        19, 1, accentColor);

    DrawTextEx(
        GetFontDefault(), description,
        (Vector2){bounds.x + 105, bounds.y + 53},
        15, 1, COLOR_STARLIGHT);
}

// --------------------------------------------------
// BACK BUTTON
// --------------------------------------------------

static void DrawTrainingBackButton(void)
{
    float x = 38;
    float y = (float)GetScreenHeight() - 91;

    Rectangle panel = {x, y, 350, 60};

    DrawRectangleRounded(
        panel, 0.16f, 10,
        COLOR_INTERFACE_BACK_PANEL);

    DrawRectangleLinesEx(
        panel, 2,
        ColorAlpha(COLOR_INTERFACE_CYAN, 190));

    Rectangle keyBox = {
        x + 10,
        y + 7,
        46,
        46};

    DrawRectangleRounded(
        keyBox, 0.15f, 8,
        COLOR_INTERFACE_BACK_KEY);

    DrawRectangleLinesEx(
        keyBox, 2, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "B",
        (Vector2){x + 24, y + 13},
        29, 1, COLOR_PURE_WHITE);

    DrawTextEx(
        GetFontDefault(), "BACK TO MAINFRAME",
        (Vector2){x + 70, y + 10},
        18, 1, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "Return to the main menu",
        (Vector2){x + 70, y + 34},
        13, 1, COLOR_STARLIGHT);

    DrawTextEx(
        GetFontDefault(), "<",
        (Vector2){x + 317, y + 15},
        26, 1, COLOR_INTERFACE_CYAN);
}

// --------------------------------------------------
// HOW TO PLAY SCREEN
// --------------------------------------------------

void DrawHowToPlayScreen(const Texture2D *bgTexture)
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    (void)bgTexture;

    // Holographic training background
    DrawTrainingBackground();

    // Top HUD
    DrawTextEx(
        GetFontDefault(), "GALACTIC PONG",
        (Vector2){35, 23},
        19, 2, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "PILOT TRAINING CENTER",
        (Vector2){screenWidth - 300, 23},
        17, 2, COLOR_INTERFACE_PURPLE);

    // Main title
    DrawCenteredText(
        "TRAINING CENTER",
        screenHeight * 0.085f,
        58, 3, COLOR_PURE_WHITE);

    DrawCenteredText(
        "MASTER THE CONTROLS. DOMINATE THE ARENA.",
        screenHeight * 0.17f,
        18, 2, COLOR_INTERFACE_CYAN);

    // Player control cards
    float cardWidth = screenWidth * 0.405f;
    float cardHeight = screenHeight * 0.255f;

    float cardY = screenHeight * 0.255f;

    DrawPlayerCard(
        (Rectangle){
            screenWidth * 0.065f,
            cardY,
            cardWidth,
            cardHeight},
        "PLAYER 01",
        "PILOT MOVEMENT",
        "Control your racket on the left side.",
        "W", "S",
        COLOR_INTERFACE_CYAN,
        0.0f);

    DrawPlayerCard(
        (Rectangle){
            screenWidth * 0.53f,
            cardY,
            cardWidth,
            cardHeight},
        "PLAYER 02",
        "PILOT MOVEMENT",
        "Control your racket on the right side.",
        "A", "Q",
        COLOR_INTERFACE_ORANGE,
        1.0f);

    // System section title
    DrawCenteredText(
        "SYSTEM CONTROLS",
        screenHeight * 0.575f,
        23, 2, COLOR_INTERFACE_PURPLE);

    // System cards
    float systemWidth = screenWidth * 0.39f;
    float systemHeight = 112;
    float systemY = screenHeight * 0.64f;

    DrawSystemControl(
        (Rectangle){
            screenWidth * 0.08f,
            systemY,
            systemWidth,
            systemHeight},
        "P",
        "TOGGLE MUSIC",
        "Enable or disable the music.",
        COLOR_INTERFACE_CYAN,
        2.0f);

    DrawSystemControl(
        (Rectangle){
            screenWidth * 0.53f,
            systemY,
            systemWidth,
            systemHeight},
        "G",
        "PAUSE GAME",
        "Pause your current battle.",
        COLOR_INTERFACE_PURPLE,
        3.0f);

    // Back button
    DrawTrainingBackButton();

    // Footer information
    DrawTextEx(
        GetFontDefault(), "GALACTIC PONG  //  PILOT HANDBOOK",
        (Vector2){
            screenWidth - 390,
            screenHeight - 38},
        14, 1,
        ColorAlpha(COLOR_STARLIGHT, 160));
}
