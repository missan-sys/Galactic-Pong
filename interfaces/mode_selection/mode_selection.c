#include "mode_selection.h"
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
               (Vector2){(GetScreenWidth() - size.x) / 2.0f, y},
               fontSize, spacing, color);
}

static void DrawTextGlow(const char *text, Vector2 position,
                         float fontSize, float spacing,
                         Color color, float intensity)
{
    DrawTextEx(GetFontDefault(), text,
               (Vector2){position.x + 2, position.y + 2},
               fontSize, spacing,
               ColorAlpha(color, 0.25f * intensity));

    DrawTextEx(GetFontDefault(), text, position,
               fontSize, spacing, color);
}

// --------------------------------------------------
// SPACE HANGAR ATMOSPHERE
// --------------------------------------------------

static void DrawHangarAtmosphere(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();
    float time = (float)GetTime();

    // Deep hangar background
    DrawRectangleGradientV(
        0, 0, width, height,
        (Color){8, 14, 35, 255},
        (Color){2, 5, 17, 255});

    // Central atmospheric light
    for (int i = 0; i < 9; i++)
    {
        float radius = 130.0f + i * 65.0f;

        float alpha = 0.025f +
                      0.012f * sinf(time * 1.1f + i * 0.6f);

        DrawCircleGradient(
            width / 2,
            height * 0.43f,
            radius,
            ColorAlpha(COLOR_INTERFACE_CYAN, alpha),
            (Color){3, 7, 20, 0});
    }

    // Left energy illumination
    DrawCircleGradient(
        width * 0.12f,
        height * 0.38f,
        height * 0.55f,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.12f),
        (Color){3, 7, 20, 0});

    // Right energy illumination
    DrawCircleGradient(
        width * 0.88f,
        height * 0.38f,
        height * 0.55f,
        ColorAlpha(COLOR_INTERFACE_PURPLE, 0.13f),
        (Color){3, 7, 20, 0});
}

// --------------------------------------------------
// HANGAR ARCHITECTURE
// --------------------------------------------------

static void DrawHangarArchitecture(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    // Upper hangar ceiling
    DrawRectangleGradientV(
        0, 0, width, (int)(height * 0.20f),
        (Color){8, 17, 39, 255},
        (Color){5, 11, 28, 0});

    // Ceiling horizontal beams
    for (int i = 0; i < 5; i++)
    {
        float y = height * (0.035f + i * 0.032f);

        float pulse = 0.35f +
                      0.25f * sinf(time * 1.5f + i);

        DrawLineEx(
            (Vector2){0, y},
            (Vector2){(float)width, y},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));
    }

    // Left structural columns
    for (int i = 0; i < 4; i++)
    {
        float x = 20.0f + i * 24.0f;

        DrawLineEx(
            (Vector2){x, height * 0.12f},
            (Vector2){x + 65.0f, height * 0.72f},
            3.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, 0.12f));

        DrawLineEx(
            (Vector2){x + 65.0f, height * 0.72f},
            (Vector2){x + 65.0f, (float)height},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, 0.10f));
    }

    // Right structural columns
    for (int i = 0; i < 4; i++)
    {
        float x = width - 20.0f - i * 24.0f;

        DrawLineEx(
            (Vector2){x, height * 0.12f},
            (Vector2){x - 65.0f, height * 0.72f},
            3.0f,
            ColorAlpha(COLOR_INTERFACE_PURPLE, 0.12f));

        DrawLineEx(
            (Vector2){x - 65.0f, height * 0.72f},
            (Vector2){x - 65.0f, (float)height},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_PURPLE, 0.10f));
    }

    // Side light strips
    for (int i = 0; i < 5; i++)
    {
        float y = height * (0.24f + i * 0.105f);

        float pulse = 0.45f +
                      0.35f * sinf(time * 2.0f + i);

        DrawRectangle(
            12,
            (int)y,
            5,
            34,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));

        DrawRectangle(
            width - 17,
            (int)y,
            5,
            34,
            ColorAlpha(COLOR_INTERFACE_PURPLE, pulse));
    }
}

// --------------------------------------------------
// HANGAR PERSPECTIVE FLOOR
// --------------------------------------------------

static void DrawHangarFloor(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float horizon = height * 0.70f;
    float time = (float)GetTime();

    // Floor base
    DrawRectangleGradientV(
        0, (int)horizon,
        width, height - (int)horizon,
        (Color){9, 20, 42, 180},
        (Color){2, 7, 20, 255});

    // Horizontal perspective lines
    for (int i = 0; i < 15; i++)
    {
        float progress = (float)i / 14.0f;

        float y = horizon +
                  progress * progress * (height - horizon);

        float alpha = 0.06f + progress * 0.15f;

        DrawLineEx(
            (Vector2){0, y},
            (Vector2){(float)width, y},
            1.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, alpha));
    }

    // Vertical perspective lines
    for (int i = -12; i <= 12; i++)
    {
        float bottomX = width / 2.0f +
                        i * width * 0.075f;

        DrawLineEx(
            (Vector2){width / 2.0f, horizon},
            (Vector2){bottomX, (float)height},
            1.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, 0.13f));
    }

    // Animated floor scanning line
    float scan = fmodf(time * 55.0f, height - horizon);

    DrawLineEx(
        (Vector2){0, horizon + scan},
        (Vector2){(float)width, horizon + scan},
        2.0f,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.20f));

    // Central floor energy strip
    DrawLineEx(
        (Vector2){width * 0.5f, horizon},
        (Vector2){width * 0.5f, (float)height},
        3.0f,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.15f));
}

// --------------------------------------------------
// HANGAR ENERGY BEAMS
// --------------------------------------------------

static void DrawHangarEnergyBeams(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    for (int i = 0; i < 4; i++)
    {
        float pulse = 0.35f +
                      0.35f * sinf(time * 1.8f + i);

        float xLeft = 45.0f + i * 28.0f;
        float xRight = width - 45.0f - i * 28.0f;

        // Left beam
        DrawLineEx(
            (Vector2){xLeft, height * 0.18f},
            (Vector2){xLeft + 80.0f, height * 0.68f},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));

        // Right beam
        DrawLineEx(
            (Vector2){xRight, height * 0.18f},
            (Vector2){xRight - 80.0f, height * 0.68f},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_PURPLE, pulse));
    }
}

// --------------------------------------------------
// HANGAR PARTICLES
// --------------------------------------------------

static void DrawHangarParticles(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    for (int i = 0; i < 45; i++)
    {
        float x = (float)((i * 137) % width);
        float baseY = (float)((i * 83) % height);

        float y = fmodf(
            baseY - time * (10.0f + i % 7),
            (float)height);

        if (y < 0)
            y += height;

        float pulse = 0.35f +
                      0.65f * sinf(time * 2.0f + i * 0.7f);

        float radius = (i % 6 == 0) ? 2.5f : 1.2f;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));
    }
}

// --------------------------------------------------
// MODE SELECTION LIGHTING
// --------------------------------------------------

static void DrawModeLighting(int selectedMode)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = (float)GetTime();

    float leftAlpha = selectedMode == 0 ? 0.15f : 0.055f;
    float rightAlpha = selectedMode == 1 ? 0.15f : 0.055f;

    float pulse = 0.85f + 0.15f * sinf(time * 2.0f);

    // Solo side lighting
    DrawCircleGradient(
        (int)(width * 0.28f),
        (int)(height * 0.56f),
        height * 0.42f,
        ColorAlpha(COLOR_INTERFACE_CYAN, leftAlpha * pulse),
        (Color){2, 7, 20, 0});

    // Multiplayer side lighting
    DrawCircleGradient(
        (int)(width * 0.72f),
        (int)(height * 0.56f),
        height * 0.42f,
        ColorAlpha(COLOR_INTERFACE_ORANGE_ALT, rightAlpha * pulse),
        (Color){2, 7, 20, 0});
}

// --------------------------------------------------
// COMPLETE HANGAR BACKGROUND
// --------------------------------------------------

static void DrawHangarBackground(int selectedMode)
{
    DrawHangarAtmosphere();
    DrawHangarArchitecture();
    DrawHangarFloor();
    DrawHangarEnergyBeams();
    DrawModeLighting(selectedMode);
    DrawHangarParticles();
}

// --------------------------------------------------
// ANIMATED ENERGY ORB
// --------------------------------------------------

static void DrawEnergyOrb(Vector2 center, Color color, float phase,
                          bool selected)
{
    float time = (float)GetTime();

    float radius = 7.0f + sinf(time * 3.0f + phase) * 2.0f;
    float offset = sinf(time * 1.4f + phase) * 9.0f;

    if (selected)
        radius += 2.0f;

    Vector2 position = {
        center.x + offset,
        center.y};

    DrawCircleV(position, radius + 16,
                ColorAlpha(color, selected ? 0.20f : 0.08f));

    DrawCircleV(position, radius + 8,
                ColorAlpha(color, selected ? 0.40f : 0.20f));

    DrawCircleV(position, radius,
                COLOR_PURE_WHITE);

    DrawCircleV(position, radius * 0.55f,
                color);
}

// --------------------------------------------------
// CARD IMAGE
// --------------------------------------------------

static void DrawCardImage(const Texture2D *texture,
                          Rectangle imageBounds,
                          Color accentColor,
                          bool selected)
{
    DrawRectangleRec(imageBounds, COLOR_INTERFACE_PANEL_DARK);

    if (texture != NULL && texture->id > 0)
    {
        Rectangle source = {
            0,
            0,
            (float)texture->width,
            (float)texture->height};

        DrawTexturePro(
            *texture,
            source,
            imageBounds,
            (Vector2){0, 0},
            0,
            WHITE);
    }

    DrawRectangleGradientV(
        (int)imageBounds.x,
        (int)(imageBounds.y + imageBounds.height * 0.55f),
        (int)imageBounds.width,
        (int)(imageBounds.height * 0.45f),
        ColorAlpha(COLOR_INTERFACE_PANEL_DARK, 0.0f),
        ColorAlpha(COLOR_INTERFACE_PANEL_DARK, 0.90f));

    // Animated scanning line
    float scan = fmodf((float)GetTime() * 75.0f,
                       imageBounds.height);

    DrawRectangle(
        (int)imageBounds.x,
        (int)(imageBounds.y + scan),
        (int)imageBounds.width,
        selected ? 3 : 2,
        ColorAlpha(accentColor, selected ? 0.35f : 0.15f));
}

// --------------------------------------------------
// MODE CARD
// --------------------------------------------------

static void DrawModeCard(Rectangle bounds,
                         const Texture2D *texture,
                         const char *number,
                         const char *title,
                         const char *description,
                         const char *detail,
                         Color accentColor,
                         float phase,
                         bool selected)
{
    float time = (float)GetTime();

    float glow = 0.75f + 0.25f * sinf(time * 2.0f + phase);

    float imageHeight = bounds.height * (selected ? 0.56f : 0.68f);

    float intensity = selected ? 1.0f : 0.55f;

    // Outer glow
    DrawRectangleRounded(
        (Rectangle){
            bounds.x - (selected ? 8 : 4),
            bounds.y - (selected ? 8 : 4),
            bounds.width + (selected ? 16 : 8),
            bounds.height + (selected ? 16 : 8)},
        0.045f,
        12,
        ColorAlpha(accentColor,
                   (selected ? 0.13f : 0.05f) * glow));

    // Card body
    DrawRectangleRounded(
        bounds, 0.045f, 12,
        COLOR_INTERFACE_PANEL_DARK);

    // Illustration
    Rectangle imageBounds = {
        bounds.x + 3,
        bounds.y + 3,
        bounds.width - 6,
        imageHeight};

    DrawCardImage(texture, imageBounds, accentColor, selected);

    // Content panel
    Rectangle contentBounds = {
        bounds.x + 3,
        bounds.y + imageHeight,
        bounds.width - 6,
        bounds.height - imageHeight - 3};

    DrawRectangleRec(contentBounds, COLOR_INTERFACE_PANEL_DARK);

    // Separator
    DrawRectangle(
        (int)bounds.x + 25,
        (int)(bounds.y + imageHeight),
        (int)bounds.width - 50,
        selected ? 3 : 2,
        ColorAlpha(accentColor, selected ? 0.85f : 0.35f));

    // Number badge
    Rectangle numberBox = {
        bounds.x + 24,
        bounds.y + 22,
        selected ? 76.0f : 62.0f,
        selected ? 54.0f : 44.0f};

    DrawRectangleRounded(
        numberBox, 0.2f, 8,
        ColorAlpha(accentColor, selected ? 0.25f : 0.12f));

    DrawRectangleLinesEx(
        numberBox, selected ? 2.5f : 1.5f,
        ColorAlpha(accentColor, selected ? 0.95f : 0.45f));

    float numberFontSize = selected ? 27.0f : 22.0f;

    Vector2 numberSize = MeasureTextEx(
        GetFontDefault(), number, numberFontSize, 2);

    DrawTextEx(
        GetFontDefault(), number,
        (Vector2){
            numberBox.x + (numberBox.width - numberSize.x) / 2,
            numberBox.y + (numberBox.height - numberFontSize) / 2},
        numberFontSize, 2, COLOR_PURE_WHITE);

    // Energy orb
    DrawEnergyOrb(
        (Vector2){
            bounds.x + bounds.width * 0.83f,
            bounds.y + imageHeight * 0.28f},
        accentColor,
        phase,
        selected);

    // Title
    float titleFontSize = selected ? 30.0f : 24.0f;

    DrawTextGlow(
        title,
        (Vector2){
            bounds.x + 30,
            bounds.y + imageHeight + (selected ? 25 : 22)},
        titleFontSize,
        2,
        accentColor,
        intensity);

    // Selected card details
    if (selected)
    {
        DrawTextEx(
            GetFontDefault(), description,
            (Vector2){
                bounds.x + 30,
                bounds.y + imageHeight + 76},
            20, 1, COLOR_STARLIGHT);

        DrawTextEx(
            GetFontDefault(), detail,
            (Vector2){
                bounds.x + 30,
                bounds.y + imageHeight + 112},
            16, 1,
            ColorAlpha(COLOR_STARLIGHT, 0.75f));

        // Deploy button
        Rectangle deployBox = {
            bounds.x + bounds.width - 195,
            bounds.y + imageHeight + 145,
            165,
            45};

        DrawRectangleRounded(
            deployBox, 0.18f, 8,
            ColorAlpha(accentColor, 0.18f));

        DrawRectangleLinesEx(
            deployBox, 2,
            ColorAlpha(accentColor, 0.95f));

        Vector2 deploySize = MeasureTextEx(
            GetFontDefault(), "[ ENTER ] DEPLOY", 17, 1);

        DrawTextEx(
            GetFontDefault(), "[ ENTER ] DEPLOY",
            (Vector2){
                deployBox.x + (deployBox.width - deploySize.x) / 2,
                deployBox.y + 12},
            17, 1, COLOR_PURE_WHITE);
    }
    else
    {
        // Compact information for inactive card
        DrawTextEx(
            GetFontDefault(), "SELECT THIS MODE",
            (Vector2){
                bounds.x + 30,
                bounds.y + imageHeight + 67},
            17, 1,
            ColorAlpha(COLOR_STARLIGHT, 0.65f));

        DrawRectangle(
            (int)bounds.x + 30,
            (int)(bounds.y + imageHeight + 105),
            85,
            3,
            ColorAlpha(accentColor, 0.55f));
    }

    // Neon border
    DrawRectangleLinesEx(
        bounds,
        selected ? 3.5f : 2.0f,
        ColorAlpha(accentColor,
                   selected ? (0.65f + 0.30f * glow) : 0.35f));

    // Corner accents
    float cornerAlpha = selected ? 0.95f : 0.45f;

    DrawRectangle(
        (int)bounds.x + 18,
        (int)bounds.y + 8,
        55, 3,
        ColorAlpha(accentColor, cornerAlpha));

    DrawRectangle(
        (int)(bounds.x + bounds.width - 73),
        (int)(bounds.y + bounds.height - 11),
        55, 3,
        ColorAlpha(accentColor, cornerAlpha));
}

// --------------------------------------------------
// BACK BUTTON
// --------------------------------------------------

static void DrawBackButton(void)
{
    float x = 38;
    float y = (float)GetScreenHeight() - 105;

    Rectangle panel = {x, y, 390, 68};

    DrawRectangleRounded(
        panel, 0.16f, 10,
        COLOR_INTERFACE_BACK_PANEL);

    DrawRectangleLinesEx(
        panel, 2,
        ColorAlpha(COLOR_INTERFACE_CYAN, 0.75f));

    Rectangle keyBox = {
        x + 12,
        y + 9,
        50,
        50};

    DrawRectangleRounded(
        keyBox, 0.15f, 8,
        COLOR_INTERFACE_BACK_KEY);

    DrawRectangleLinesEx(
        keyBox, 2,
        COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "B",
        (Vector2){x + 27, y + 16},
        31, 1, COLOR_PURE_WHITE);

    DrawTextEx(
        GetFontDefault(), "BACK TO MAINFRAME",
        (Vector2){x + 78, y + 12},
        20, 1, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "Return to the main menu",
        (Vector2){x + 78, y + 38},
        14, 1, COLOR_STARLIGHT);

    DrawTextEx(
        GetFontDefault(), "<",
        (Vector2){x + 350, y + 17},
        30, 1, COLOR_INTERFACE_CYAN);
}

// --------------------------------------------------
// MODE SELECTION SCREEN
// --------------------------------------------------

void DrawModeSelectionScreen(
    const Texture2D *bgTexture,
    const Texture2D *soloTexture,
    const Texture2D *multiplayerTexture,
    int selectedMode)
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Safety
    if (selectedMode < 0 || selectedMode > 1)
        selectedMode = 0;

    (void)bgTexture;

    // Hangar background
    DrawHangarBackground(selectedMode);

    // Top HUD
    DrawTextEx(
        GetFontDefault(), "GALACTIC PONG",
        (Vector2){35, 25},
        20, 2, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "MISSION CONFIGURATION",
        (Vector2){screenWidth - 300, 25},
        18, 2, COLOR_COSMIC_PURPLE);

    // Main title
    DrawCenteredText(
        "SELECT BATTLE MODE",
        screenHeight * 0.105f,
        61, 3, COLOR_PURE_WHITE);

    DrawCenteredText(
        "CHOOSE YOUR WAY TO ENTER THE BATTLE",
        screenHeight * 0.19f,
        19, 2, COLOR_INTERFACE_CYAN);

    // Card animation
    static float cardScales[2] = {1.0f, 1.0f};

    float delta = GetFrameTime() * 6.0f;

    if (delta > 1.0f)
        delta = 1.0f;

    for (int i = 0; i < 2; i++)
    {
        float targetScale = (i == selectedMode) ? 1.06f : 0.88f;

        cardScales[i] += (targetScale - cardScales[i]) * delta;
    }

    // Card layout
    float baseWidth = screenWidth * 0.37f;
    float baseHeight = screenHeight * 0.50f;

    float centerY = screenHeight * 0.575f;

    float centers[2] = {
        screenWidth * 0.28f,
        screenWidth * 0.72f};

    const Texture2D *textures[2] = {
        soloTexture,
        multiplayerTexture};

    const char *numbers[2] = {
        "01",
        "02"};

    const char *titles[2] = {
        "SOLO MISSION",
        "MULTIPLAYER COMBAT"};

    const char *descriptions[2] = {
        "ONE PILOT. ONE CHALLENGE.",
        "TWO PILOTS. ONE ARENA."};

    const char *details[2] = {
        "Face the AI and prove your skills.",
        "Challenge another player locally."};

    Color accents[2] = {
        COLOR_INTERFACE_CYAN,
        COLOR_INTERFACE_ORANGE_ALT};

    // Draw inactive card first, selected card last
    int firstCard = (selectedMode == 0) ? 1 : 0;

    for (int order = 0; order < 2; order++)
    {
        int i = (order == 0) ? firstCard : selectedMode;

        float cardWidth = baseWidth * cardScales[i];
        float cardHeight = baseHeight * cardScales[i];

        Rectangle bounds = {
            centers[i] - cardWidth / 2.0f,
            centerY - cardHeight / 2.0f,
            cardWidth,
            cardHeight};

        DrawModeCard(
            bounds,
            textures[i],
            numbers[i],
            titles[i],
            descriptions[i],
            details[i],
            accents[i],
            (float)i * 2.0f,
            i == selectedMode);
    }

    // Bottom controls
    DrawBackButton();

    DrawCenteredText(
        "<  LEFT       ENTER  SELECT       RIGHT  >",
        screenHeight - 82,
        19, 2, COLOR_STARLIGHT);

    DrawTextEx(
        GetFontDefault(), "GALACTIC PONG  //  MISSION SELECTOR",
        (Vector2){
            screenWidth - 390,
            screenHeight - 42},
        13, 1,
        ColorAlpha(COLOR_STARLIGHT, 0.60f));
}
