
#include "end_screen.h"
#include "colors.h"

#include <math.h>
#include <stdbool.h>

// ==================================================
// ANIMATION HELPERS
// ==================================================

static float GetEndTime(void)
{
    return (float)GetTime();
}

static float GetEndPulse(float speed)
{
    return 0.5f + 0.5f * sinf(GetEndTime() * speed);
}

// ==================================================
// TEXT HELPERS
// ==================================================

static void DrawCenteredText(
    const char *text,
    float y,
    float fontSize,
    float spacing,
    Color color)
{
    Font font = GetFontDefault();

    Vector2 textSize = MeasureTextEx(
        font,
        text,
        fontSize,
        spacing);

    DrawTextEx(
        font,
        text,
        (Vector2){
            (GetScreenWidth() - textSize.x) / 2.0f,
            y},
        fontSize,
        spacing,
        color);
}

// ==================================================
// BACKGROUND
// ==================================================

static void DrawEndBackground(bool victory)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    Color accent = victory
                       ? COLOR_COSMIC_GREEN
                       : COLOR_PLASMA_RED;

    Color secondary = victory
                          ? COLOR_STELLAR_GOLD
                          : COLOR_COSMIC_PURPLE;

    // Deep space gradient
    DrawRectangleGradientV(
        0,
        0,
        width,
        height,
        COLOR_DEEP_SPACE,
        COLOR_SPACE_BLACK);

    // Main atmospheric glow
    DrawCircleGradient(
        (Vector2){width / 2.0f, height / 2.0f},
        (float)height * 0.72f,
        ColorAlpha(accent, 0.18f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Secondary glow
    DrawCircleGradient(
        (Vector2){width / 2.0f, height / 2.0f},
        (float)height * 0.42f,
        ColorAlpha(secondary, 0.09f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Dark cinematic overlay
    DrawRectangle(
        0,
        0,
        width,
        height,
        ColorAlpha(COLOR_SPACE_BLACK, 0.30f));
}

// ==================================================
// BACKGROUND PARTICLES
// ==================================================

static void DrawEndParticles(bool victory)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = GetEndTime();

    Color primary = victory
                        ? COLOR_STELLAR_GOLD
                        : COLOR_PLASMA_RED;

    Color secondary = victory
                          ? COLOR_COSMIC_GREEN
                          : COLOR_COSMIC_PURPLE;

    for (int i = 0; i < 75; i++)
    {
        float baseX = (float)((i * 137) % width);
        float baseY = (float)((i * 83) % height);

        float x = baseX + sinf(time * 0.65f + (float)i) * 15.0f;
        float y;

        if (victory)
        {
            y = fmodf(
                baseY - time * (18.0f + (float)(i % 12) * 3.0f) + (float)height,
                (float)height);
        }
        else
        {
            y = baseY + sinf(time * 0.5f + (float)i * 0.4f) * 20.0f;
        }

        float pulse = GetEndPulse(1.5f + (float)(i % 3));
        float alpha = 0.12f + pulse * 0.25f;
        float radius = (i % 5 == 0) ? 2.2f : 1.2f;

        Color particleColor = (i % 3 == 0)
                                  ? secondary
                                  : primary;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(particleColor, alpha));
    }
}

// ==================================================
// BACKGROUND ORBITAL EFFECTS
// ==================================================

static void DrawEndAtmosphere(bool victory)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = GetEndTime();

    Color accent = victory
                       ? COLOR_STELLAR_GOLD
                       : COLOR_PLASMA_RED;

    Color secondary = victory
                          ? COLOR_COSMIC_GREEN
                          : COLOR_COSMIC_PURPLE;

    float pulse = GetEndPulse(1.2f);

    // Large orbital rings
    DrawEllipseLines(
        width / 2,
        height / 2,
        width * 0.38f + sinf(time * 0.5f) * 8.0f,
        height * 0.31f,
        ColorAlpha(accent, 0.10f + pulse * 0.04f));

    DrawEllipseLines(
        width / 2,
        height / 2,
        width * 0.44f,
        height * 0.38f + cosf(time * 0.4f) * 6.0f,
        ColorAlpha(secondary, 0.07f));

    // Orbiting energy points
    float angle = time * 0.35f;

    Vector2 point1 = {
        width * 0.5f + cosf(angle) * width * 0.38f,
        height * 0.5f + sinf(angle) * height * 0.31f};

    Vector2 point2 = {
        width * 0.5f + cosf(angle + PI) * width * 0.38f,
        height * 0.5f + sinf(angle + PI) * height * 0.31f};

    DrawCircleV(
        point1,
        3.0f,
        ColorAlpha(accent, 0.8f));

    DrawCircleV(
        point2,
        2.5f,
        ColorAlpha(secondary, 0.75f));
}

// ==================================================
// PANEL
// ==================================================

static void DrawEndPanel(
    Rectangle panel,
    Color accent)
{
    float pulse = GetEndPulse(2.0f);

    // Outer glow
    DrawRectangleRounded(
        (Rectangle){
            panel.x - 12,
            panel.y - 12,
            panel.width + 24,
            panel.height + 24},
        0.08f,
        12,
        ColorAlpha(accent, 0.035f + pulse * 0.025f));

    // Main panel
    DrawRectangleRounded(
        panel,
        0.08f,
        12,
        ColorAlpha(COLOR_INTERFACE_PANEL_DARK, 0.97f));

    // Main border
    DrawRectangleRoundedLinesEx(
        panel,
        0.08f,
        12,
        2.0f,
        ColorAlpha(accent, 0.65f + pulse * 0.20f));

    // Inner border
    DrawRectangleRoundedLinesEx(
        (Rectangle){
            panel.x + 7,
            panel.y + 7,
            panel.width - 14,
            panel.height - 14},
        0.07f,
        12,
        1.0f,
        ColorAlpha(COLOR_INTERFACE_PURPLE, 0.35f));

    // Top luminous line
    DrawRectangle(
        (int)(panel.x + panel.width * 0.25f),
        (int)panel.y,
        (int)(panel.width * 0.50f),
        3,
        accent);
}

// ==================================================
// PANEL CORNERS
// ==================================================

static void DrawEndPanelCorners(
    Rectangle panel,
    Color accent)
{
    float length = 23.0f;
    float thickness = 3.0f;

    // Top left
    DrawRectangle(
        (int)panel.x,
        (int)panel.y,
        (int)length,
        (int)thickness,
        accent);

    DrawRectangle(
        (int)panel.x,
        (int)panel.y,
        (int)thickness,
        (int)length,
        accent);

    // Top right
    DrawRectangle(
        (int)(panel.x + panel.width - length),
        (int)panel.y,
        (int)length,
        (int)thickness,
        accent);

    DrawRectangle(
        (int)(panel.x + panel.width - thickness),
        (int)panel.y,
        (int)thickness,
        (int)length,
        accent);

    // Bottom left
    DrawRectangle(
        (int)panel.x,
        (int)(panel.y + panel.height - thickness),
        (int)length,
        (int)thickness,
        accent);

    DrawRectangle(
        (int)panel.x,
        (int)(panel.y + panel.height - length),
        (int)thickness,
        (int)length,
        accent);

    // Bottom right
    DrawRectangle(
        (int)(panel.x + panel.width - length),
        (int)(panel.y + panel.height - thickness),
        (int)length,
        (int)thickness,
        accent);

    DrawRectangle(
        (int)(panel.x + panel.width - thickness),
        (int)(panel.y + panel.height - length),
        (int)thickness,
        (int)length,
        accent);
}

// ==================================================
// VICTORY SYMBOL
// ==================================================

static void DrawVictorySymbol(
    Vector2 center,
    float radius)
{
    float pulse = GetEndPulse(2.5f);

    // Outer energy ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)(radius + 13.0f + pulse * 5.0f),
        ColorAlpha(COLOR_STELLAR_GOLD, 0.30f));

    // Main ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)radius,
        ColorAlpha(COLOR_COSMIC_GREEN, 0.90f));

    // Inner glow
    DrawCircle(
        (int)center.x,
        (int)center.y,
        (int)(radius - 5.0f),
        ColorAlpha(COLOR_COSMIC_GREEN, 0.12f));

    // Inner decorative ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)(radius * 0.68f),
        ColorAlpha(COLOR_STELLAR_GOLD, 0.35f));

    // Check mark
    DrawLineEx(
        (Vector2){
            center.x - radius * 0.42f,
            center.y},
        (Vector2){
            center.x - radius * 0.08f,
            center.y + radius * 0.32f},
        5.0f,
        COLOR_LASER_GREEN);

    DrawLineEx(
        (Vector2){
            center.x - radius * 0.08f,
            center.y + radius * 0.32f},
        (Vector2){
            center.x + radius * 0.48f,
            center.y - radius * 0.38f},
        5.0f,
        COLOR_LASER_GREEN);
}

// ==================================================
// DEFEAT SYMBOL
// ==================================================

static void DrawDefeatSymbol(
    Vector2 center,
    float radius)
{
    float pulse = GetEndPulse(2.5f);

    // Outer energy ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)(radius + 13.0f + pulse * 5.0f),
        ColorAlpha(COLOR_PLASMA_RED, 0.30f));

    // Main ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)radius,
        ColorAlpha(COLOR_PLASMA_RED, 0.90f));

    // Inner glow
    DrawCircle(
        (int)center.x,
        (int)center.y,
        (int)(radius - 5.0f),
        ColorAlpha(COLOR_PLASMA_RED, 0.12f));

    // Inner decorative ring
    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        (int)(radius * 0.68f),
        ColorAlpha(COLOR_COSMIC_PURPLE, 0.40f));

    // Cross mark
    DrawLineEx(
        (Vector2){
            center.x - radius * 0.30f,
            center.y - radius * 0.30f},
        (Vector2){
            center.x + radius * 0.30f,
            center.y + radius * 0.30f},
        5.0f,
        COLOR_PLASMA_RED);

    DrawLineEx(
        (Vector2){
            center.x + radius * 0.30f,
            center.y - radius * 0.30f},
        (Vector2){
            center.x - radius * 0.30f,
            center.y + radius * 0.30f},
        5.0f,
        COLOR_PLASMA_RED);
}

// ==================================================
// RESULT HEADER
// ==================================================

static void DrawEndHeader(
    Rectangle panel,
    bool victory,
    Color accent)
{
    float pulse = GetEndPulse(2.5f);

    DrawCenteredText(
        "GALACTIC PONG  //  MATCH RESULT",
        panel.y + 35.0f,
        12.0f,
        2.0f,
        ColorAlpha(COLOR_SILVER, 0.80f));

    DrawCenteredText(
        victory ? "VICTORY" : "DEFEAT",
        panel.y + 190.0f,
        48.0f,
        4.0f,
        victory
            ? ColorAlpha(COLOR_STELLAR_GOLD, 0.85f + pulse * 0.15f)
            : ColorAlpha(COLOR_PLASMA_RED, 0.85f + pulse * 0.15f));

    DrawCenteredText(
        victory ? "MISSION ACCOMPLISHED" : "MISSION FAILED",
        panel.y + 250.0f,
        15.0f,
        2.0f,
        COLOR_PURE_WHITE);

    DrawRectangle(
        (int)(panel.x + 75.0f),
        (int)(panel.y + 295.0f),
        (int)(panel.width - 150.0f),
        1,
        ColorAlpha(accent, 0.40f));

    DrawCenteredText(
        victory
            ? "YOU CONQUERED THE ARENA"
            : "THE GALAXY AWAITS YOUR RETURN",
        panel.y + 322.0f,
        11.0f,
        1.2f,
        ColorAlpha(COLOR_SILVER, 0.85f));
}

// ==================================================
// MAIN END SCREEN
// ==================================================

void DrawEndScreen(GameScreen currentScreen)
{
    bool victory = (currentScreen == ENDINGV);

    int width = GetScreenWidth();
    int height = GetScreenHeight();

    Color accent = victory
                       ? COLOR_COSMIC_GREEN
                       : COLOR_PLASMA_RED;

    // Background
    DrawEndBackground(victory);
    DrawEndAtmosphere(victory);
    DrawEndParticles(victory);

    // Responsive panel
    float panelWidth = fminf(560.0f, (float)width * 0.88f);
    float panelHeight = fminf(450.0f, (float)height * 0.90f);

    if (panelWidth < 300.0f)
        panelWidth = 300.0f;

    if (panelHeight < 370.0f)
        panelHeight = 370.0f;

    Rectangle panel = {
        ((float)width - panelWidth) / 2.0f,
        ((float)height - panelHeight) / 2.0f,
        panelWidth,
        panelHeight};

    // Main panel
    DrawEndPanel(panel, accent);
    DrawEndPanelCorners(panel, accent);

    // Result symbol
    Vector2 symbolCenter = {
        width / 2.0f,
        panel.y + 125.0f};

    if (victory)
    {
        DrawVictorySymbol(symbolCenter, 42.0f);
    }
    else
    {
        DrawDefeatSymbol(symbolCenter, 42.0f);
    }

    // Result texts
    DrawEndHeader(panel, victory, accent);

    // Footer instruction
    float footerPulse = GetEndPulse(2.0f);

    DrawCenteredText(
        "PRESS ENTER TO CONTINUE",
        panel.y + panel.height - 32.0f,
        11.0f,
        1.5f,
        ColorAlpha(accent, 0.65f + footerPulse * 0.35f));
}
