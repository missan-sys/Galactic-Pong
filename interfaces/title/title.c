
#include "title.h"
#include "colors.h"

#include <math.h>
#include <stdbool.h>
#include <stddef.h>

// ==========================================
// PROCEDURAL SPACE BACKGROUND
// ==========================================

static void DrawSpaceNebula(int screenWidth, int screenHeight)
{
    float time = (float)GetTime();

    // Base atmospheric colors
    DrawRectangleGradientV(
        0, 0, screenWidth, screenHeight,
        (Color){12, 8, 38, 255},
        (Color){3, 5, 20, 255});

    // Purple nebula - left side
    DrawCircleGradient(
        (int)(screenWidth * 0.18f + sinf(time * 0.12f) * 20),
        (int)(screenHeight * 0.42f),
        screenWidth * 0.30f,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.20f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Blue nebula - right side
    DrawCircleGradient(
        (int)(screenWidth * 0.85f + cosf(time * 0.10f) * 25),
        (int)(screenHeight * 0.30f),
        screenWidth * 0.28f,
        ColorAlpha(COLOR_NEON_BLUE, 0.19f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Central violet atmospheric cloud
    DrawCircleGradient(
        (int)(screenWidth * 0.52f),
        (int)(screenHeight * 0.52f),
        screenWidth * 0.36f,
        ColorAlpha(COLOR_VOID_PURPLE, 0.15f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Additional moving nebula clouds
    for (int i = 0; i < 9; i++)
    {
        float phase = (float)i * 1.7f;

        float x = screenWidth *
                      (0.12f + (i % 5) * 0.19f) +
                  sinf(time * 0.15f + phase) * 25.0f;

        float y = screenHeight *
                      (0.20f + (i % 3) * 0.27f) +
                  cosf(time * 0.12f + phase) * 15.0f;

        float radius = screenWidth * (0.055f + (i % 3) * 0.025f);

        Color cloudColor = (i % 2 == 0)
                               ? COLOR_COSMIC_PURPLE
                               : COLOR_NEON_BLUE;

        DrawCircleGradient(
            (int)x,
            (int)y,
            radius,
            ColorAlpha(cloudColor, 0.10f),
            ColorAlpha(COLOR_DEEP_SPACE, 0.0f));
    }
}

// ==========================================
// DISTANT PLANET
// ==========================================

static void DrawDistantPlanet(int screenWidth, int screenHeight)
{
    float time = (float)GetTime();

    Vector2 center = {
        screenWidth * 0.13f,
        screenHeight * 0.72f};

    float radius = screenHeight * 0.115f;

    float pulse = 0.65f + sinf(time * 0.8f) * 0.08f;

    // Atmospheric glow
    DrawCircleGradient(
        (int)center.x,
        (int)center.y,
        radius * 1.75f,
        ColorAlpha(COLOR_NEON_BLUE, 0.18f * pulse),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Planet rings behind the planet
    DrawRing(
        center,
        radius * 1.25f,
        radius * 1.48f,
        190,
        350,
        100,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.65f));

    DrawRing(
        center,
        radius * 1.30f,
        radius * 1.35f,
        190,
        350,
        100,
        ColorAlpha(COLOR_ICE_BLUE, 0.55f));

    // Planet surface
    DrawCircleGradient(
        (int)center.x,
        (int)center.y,
        radius,
        (Color){75, 65, 145, 255},
        (Color){9, 12, 40, 255});

    // Surface details
    DrawCircleGradient(
        (int)(center.x - radius * 0.25f),
        (int)(center.y - radius * 0.25f),
        radius * 0.42f,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.35f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    DrawCircle(
        (int)(center.x + radius * 0.25f),
        (int)(center.y + radius * 0.35f),
        radius * 0.13f,
        ColorAlpha(COLOR_NEON_BLUE, 0.18f));

    // Planet atmosphere border
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        radius,
        ColorAlpha(COLOR_ICE_BLUE, 0.45f));

    // Foreground part of the rings
    DrawRing(
        center,
        radius * 1.25f,
        radius * 1.48f,
        10,
        170,
        100,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.75f));
}

// ==========================================
// DISTANT STARS
// ==========================================

static void DrawTitleStars(int screenWidth, int screenHeight)
{
    float time = (float)GetTime();

    for (int i = 0; i < 150; i++)
    {
        float speed = 5.0f + (i % 5) * 5.0f;

        float x = fmodf(
            i * 127.0f + time * speed,
            (float)screenWidth);

        float y = fmodf(
            i * 67.0f + sinf(time * 0.7f + i) * 12.0f,
            (float)screenHeight);

        if (y < 0)
            y += screenHeight;

        float brightness = 0.25f +
                           (sinf(time * 2.0f + i * 0.7f) + 1.0f) * 0.30f;

        float radius = (i % 8 == 0) ? 2.2f : 1.1f;

        Color starColor = (i % 4 == 0)
                              ? COLOR_ICE_CYAN
                              : COLOR_STARLIGHT;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(starColor, brightness));
    }
}

// ==========================================
// FLOATING SPACE PARTICLES
// ==========================================

static void DrawSpaceParticles(int screenWidth, int screenHeight)
{
    float time = (float)GetTime();

    for (int i = 0; i < 25; i++)
    {
        float x = fmodf(
            i * 173.0f + sinf(time * 0.4f + i) * 35.0f,
            (float)screenWidth);

        float y = fmodf(
            i * 113.0f - time * (9.0f + i % 4 * 3.0f),
            (float)screenHeight);

        if (y < 0)
            y += screenHeight;

        float pulse = 0.35f +
                      (sinf(time * 1.5f + i) + 1.0f) * 0.20f;

        DrawCircleV(
            (Vector2){x, y},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_CYAN, pulse));
    }
}

// ==========================================
// CENTERED GLOW TEXT
// ==========================================

static void DrawCenteredGlowText(
    const char *text,
    float centerX,
    float y,
    float fontSize,
    float spacing,
    Color mainColor,
    Color glowColor)
{
    Font font = GetFontDefault();
    Vector2 textSize = MeasureTextEx(font, text, fontSize, spacing);

    Vector2 position = {
        centerX - textSize.x / 2.0f,
        y};

    DrawTextEx(font, text,
               (Vector2){position.x - 3, position.y},
               fontSize, spacing, ColorAlpha(glowColor, 0.18f));

    DrawTextEx(font, text,
               (Vector2){position.x + 3, position.y},
               fontSize, spacing, ColorAlpha(glowColor, 0.25f));

    DrawTextEx(font, text,
               (Vector2){position.x, position.y + 2},
               fontSize, spacing, ColorAlpha(glowColor, 0.55f));

    DrawTextEx(font, text, position,
               fontSize, spacing, mainColor);
}

// ==========================================
// TITLE MENU PANEL
// ==========================================

static void DrawTitleMenuPanel(
    float x,
    float y,
    float width,
    float height,
    const char *key,
    const char *label,
    Color accent,
    bool featured)
{
    Rectangle panel = {x, y, width, height};

    float pulse = 0.85f + sinf((float)GetTime() * 3.0f) * 0.15f;

    Color borderColor = ColorAlpha(
        accent,
        featured ? pulse : 0.55f);

    // Panel background
    DrawRectangleGradientV(
        (int)x, (int)y,
        (int)width, (int)height,
        ColorAlpha(COLOR_COSMIC_NAVY, 0.94f),
        ColorAlpha(COLOR_SPACE_BLACK, 0.96f));

    // Neon border
    DrawRectangleLinesEx(panel, 2.0f, borderColor);

    // Left accent
    DrawRectangle(
        (int)x,
        (int)y + 8,
        5,
        (int)height - 16,
        accent);

    // Keyboard key
    float keyBoxWidth = (key[0] == 'E' && key[1] == 'N')
                            ? 88.0f
                            : 60.0f;

    Rectangle keyBox = {
        x + 25,
        y + 15,
        keyBoxWidth,
        height - 30};

    DrawRectangle(
        (int)keyBox.x,
        (int)keyBox.y,
        (int)keyBox.width,
        (int)keyBox.height,
        ColorAlpha(accent, 0.12f));

    DrawRectangleLinesEx(
        keyBox,
        1.5f,
        ColorAlpha(accent, 0.85f));

    Vector2 keySize = MeasureTextEx(
        GetFontDefault(), key, 26, 1);

    DrawTextEx(
        GetFontDefault(),
        key,
        (Vector2){
            keyBox.x + (keyBox.width - keySize.x) / 2,
            keyBox.y + (keyBox.height - keySize.y) / 2},
        26,
        1,
        COLOR_STARLIGHT);

    // Action label
    DrawTextEx(
        GetFontDefault(),
        label,
        (Vector2){x + 25 + keyBoxWidth + 25, y + 22},
        29,
        2,
        featured ? COLOR_PURE_WHITE : COLOR_STARLIGHT);

    // Right arrow
    DrawTextEx(
        GetFontDefault(),
        ">",
        (Vector2){x + width - 48, y + 20},
        32,
        1,
        ColorAlpha(accent, featured ? pulse : 0.7f));
}

// ==========================================
// GALACTIC PONG - TITLE SCREEN
// ==========================================

void DrawTitleScreen(const Texture2D *bgTexture)
{
    // Kept for compatibility with the existing main.c.
    // The procedural background no longer uses an image.
    (void)bgTexture;

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    float centerX = screenWidth / 2.0f;

    ClearBackground(COLOR_DEEP_SPACE);

    // 1. PROCEDURAL SPACE BACKGROUND

    DrawSpaceNebula(screenWidth, screenHeight);

    DrawDistantPlanet(screenWidth, screenHeight);

    DrawTitleStars(screenWidth, screenHeight);

    DrawSpaceParticles(screenWidth, screenHeight);

    // Dark cinematic overlay
    DrawRectangleGradientV(
        0, 0,
        screenWidth, screenHeight,
        ColorAlpha(COLOR_VOID_PURPLE, 0.35f),
        ColorAlpha(COLOR_SPACE_BLACK, 0.68f));

    // Atmospheric side shadows
    DrawRectangleGradientH(
        0, 0,
        screenWidth, screenHeight,
        ColorAlpha(COLOR_SPACE_BLACK, 0.48f),
        ColorAlpha(COLOR_VOID_PURPLE, 0.05f));

    // 2. TOP HUD

    DrawTextEx(
        GetFontDefault(),
        "GALACTIC NETWORK // SYSTEM ONLINE",
        (Vector2){45, 35},
        18, 1,
        ColorAlpha(COLOR_ICE_CYAN, 0.8f));

    DrawTextEx(
        GetFontDefault(),
        "MAINFRAME ACCESS",
        (Vector2){screenWidth - 240, 35},
        18, 1,
        ColorAlpha(COLOR_LAVENDER, 0.8f));

    DrawRectangle(
        45, 65,
        screenWidth - 90, 2,
        ColorAlpha(COLOR_NEON_BLUE, 0.45f));

    // 3. MAIN TITLE

    float titleY = screenHeight * 0.19f;

    DrawCircleGradient(
        (int)centerX,
        (int)(titleY + 50),
        210,
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.15f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    DrawCenteredGlowText(
        "GALACTIC PONG",
        centerX,
        titleY,
        112,
        5,
        COLOR_PURE_WHITE,
        COLOR_NEON_BLUE);

    // Subtitle
    DrawCenteredGlowText(
        "THE COSMIC BATTLE BEGINS",
        centerX,
        titleY + 125,
        25,
        4,
        COLOR_SUPERNOVA,
        COLOR_COSMIC_PURPLE);

    // University identity
    const char *university =
        "UNIVERSITE ABDERAHMANE MIRA - BEJAIA";

    Vector2 universitySize = MeasureTextEx(
        GetFontDefault(), university, 18, 2);

    DrawTextEx(
        GetFontDefault(),
        university,
        (Vector2){
            centerX - universitySize.x / 2,
            titleY + 170},
        18,
        2,
        ColorAlpha(COLOR_MOONLIGHT, 0.8f));

    // 4. MENU PANELS

    float panelWidth = fminf(640.0f, screenWidth * 0.55f);
    float panelHeight = 76.0f;
    float panelX = centerX - panelWidth / 2.0f;

    float startY = screenHeight * 0.55f;
    float spacing = 96.0f;

    DrawTitleMenuPanel(
        panelX, startY,
        panelWidth, panelHeight,
        "ENTER", "START GAME",
        COLOR_NEON_BLUE, true);

    DrawTitleMenuPanel(
        panelX, startY + spacing,
        panelWidth, panelHeight,
        "H", "HOW TO PLAY",
        COLOR_COSMIC_PURPLE, false);

    DrawTitleMenuPanel(
        panelX, startY + spacing * 2,
        panelWidth, panelHeight,
        "ESC", "QUIT GAME",
        COLOR_SUPERNOVA, false);

    // 5. BOTTOM HUD

    float footerY = screenHeight - 55.0f;

    DrawRectangle(
        45,
        footerY - 15,
        screenWidth - 90,
        1,
        ColorAlpha(COLOR_NEON_BLUE, 0.35f));

    const char *footer =
        "ENTER : PLAY     |     H : INSTRUCTIONS     |     ESC : EXIT";

    Vector2 footerSize = MeasureTextEx(
        GetFontDefault(), footer, 17, 2);

    DrawTextEx(
        GetFontDefault(),
        footer,
        (Vector2){
            centerX - footerSize.x / 2,
            footerY},
        17,
        2,
        ColorAlpha(COLOR_SILVER, 0.85f));
}
