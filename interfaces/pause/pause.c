#include "pause.h"
#include "colors.h"

#include <math.h>

// ==================================================
// PAUSE SELECTION
// ==================================================

static int pauseSelection = 0;

void SetPauseSelection(int selection)
{
    if (selection < 0)
        selection = 0;

    if (selection > 2)
        selection = 2;

    pauseSelection = selection;
}

// ==================================================
// ANIMATION HELPERS
// ==================================================

static float GetPauseTime(void)
{
    return (float)GetTime();
}

static float GetPausePulse(float speed)
{
    return 0.5f + 0.5f * sinf(GetPauseTime() * speed);
}

// ==================================================
// THEME
// ==================================================

static Color GetPauseAccent(GameScreen screen)
{
    switch (screen)
    {
    case GAMEPLAYF:
    case PAUSEF:
        return COLOR_COSMIC_GREEN;

    case GAMEPLAYM:
    case PAUSEM:
        return COLOR_STELLAR_GOLD;

    case GAMEPLAYD:
    case PAUSED:
        return COLOR_PLASMA_RED;

    case GAMEPLAYMUL:
    case PAUSEMUL:
        return COLOR_COSMIC_PURPLE;

    default:
        return COLOR_NEON_CYAN;
    }
}

static Color GetPauseSecondary(GameScreen screen)
{
    switch (screen)
    {
    case GAMEPLAYF:
    case PAUSEF:
        return COLOR_NEON_CYAN;

    case GAMEPLAYM:
    case PAUSEM:
        return COLOR_INTERFACE_ORANGE;

    case GAMEPLAYD:
    case PAUSED:
        return COLOR_COSMIC_PURPLE;

    case GAMEPLAYMUL:
    case PAUSEMUL:
        return COLOR_NEON_CYAN;

    default:
        return COLOR_NEON_BLUE;
    }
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

    Vector2 size = MeasureTextEx(
        font,
        text,
        fontSize,
        spacing);

    DrawTextEx(
        font,
        text,
        (Vector2){
            (GetScreenWidth() - size.x) / 2.0f,
            y},
        fontSize,
        spacing,
        color);
}

// ==================================================
// BACKGROUND
// ==================================================

static void DrawPauseBackground(GameScreen screen)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    Color accent = GetPauseAccent(screen);
    Color secondary = GetPauseSecondary(screen);

    // Dark space background
    DrawRectangleGradientV(
        0,
        0,
        width,
        height,
        COLOR_DEEP_SPACE,
        COLOR_SPACE_BLACK);

    // Main atmospheric glow
    DrawCircleGradient(
        (Vector2){
            width / 2.0f,
            height / 2.0f},
        (float)height * 0.75f,
        ColorAlpha(accent, 0.13f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Secondary atmospheric glow
    DrawCircleGradient(
        (Vector2){
            width / 2.0f,
            height / 2.0f},
        (float)height * 0.42f,
        ColorAlpha(secondary, 0.08f),
        ColorAlpha(COLOR_DEEP_SPACE, 0.0f));

    // Dark overlay
    DrawRectangle(
        0,
        0,
        width,
        height,
        ColorAlpha(COLOR_SPACE_BLACK, 0.38f));
}

// ==================================================
// BACKGROUND PARTICLES
// ==================================================

static void DrawPauseParticles(GameScreen screen)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = GetPauseTime();

    Color accent = GetPauseAccent(screen);
    Color secondary = GetPauseSecondary(screen);

    for (int i = 0; i < 65; i++)
    {
        float x = (float)((i * 137) % width);
        float baseY = (float)((i * 83) % height);

        float y = baseY +
                  sinf(time * 0.65f + (float)i) * 13.0f;

        float pulse = GetPausePulse(
            1.5f + (float)(i % 4));

        float alpha = 0.12f + pulse * 0.28f;

        Color particleColor = (i % 4 == 0)
                                  ? secondary
                                  : accent;

        float radius = (i % 5 == 0) ? 2.2f : 1.3f;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(particleColor, alpha));
    }
}

// ==================================================
// BACKGROUND DECORATIONS
// ==================================================

static void DrawPauseDecorations(GameScreen screen)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    float time = GetPauseTime();

    Color accent = GetPauseAccent(screen);
    Color secondary = GetPauseSecondary(screen);

    float centerX = width * 0.5f;
    float centerY = height * 0.5f;

    float pulse = GetPausePulse(1.2f);

    // Animated orbital rings
    DrawEllipseLines(
        (int)centerX,
        (int)centerY,
        width * 0.37f + sinf(time) * 8.0f,
        height * 0.30f,
        ColorAlpha(accent, 0.09f + pulse * 0.05f));

    DrawEllipseLines(
        (int)centerX,
        (int)centerY,
        width * 0.43f,
        height * 0.37f + cosf(time * 0.7f) * 6.0f,
        ColorAlpha(secondary, 0.07f));

    // Small orbital points
    float orbitX = centerX +
                   cosf(time * 0.35f) * width * 0.36f;

    float orbitY = centerY +
                   sinf(time * 0.35f) * height * 0.29f;

    DrawCircleV(
        (Vector2){orbitX, orbitY},
        3.0f,
        ColorAlpha(accent, 0.75f));

    DrawCircleV(
        (Vector2){width - orbitX, height - orbitY},
        2.5f,
        ColorAlpha(secondary, 0.65f));

    // Subtle horizontal scan lines
    for (int i = 0; i < 8; i++)
    {
        float y = (float)(i * height / 8);

        DrawLine(
            0,
            (int)y,
            width,
            (int)y,
            ColorAlpha(COLOR_PURE_WHITE, 0.018f));
    }
}

// ==================================================
// PANEL
// ==================================================

static void DrawPausePanel(Rectangle panel, Color accent)
{
    float pulse = GetPausePulse(2.0f);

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
        (int)(panel.width * 0.5f),
        3,
        accent);
}

// ==================================================
// PANEL CORNERS
// ==================================================

static void DrawPanelCorners(Rectangle panel, Color accent)
{
    float length = 22.0f;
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
// BUTTON
// ==================================================

static void DrawPauseButton(
    Rectangle button,
    const char *label,
    Color accent,
    bool selected)
{
    float pulse = GetPausePulse(2.5f);

    Color background = selected
                           ? ColorAlpha(accent, 0.16f + pulse * 0.07f)
                           : ColorAlpha(COLOR_INTERFACE_PANEL_LIGHT, 0.20f);

    Color border = selected
                       ? ColorAlpha(accent, 0.75f + pulse * 0.20f)
                       : ColorAlpha(COLOR_NEBULA_GRAY, 0.30f);

    // Selected outer glow
    if (selected)
    {
        DrawRectangleRounded(
            (Rectangle){
                button.x - 3,
                button.y - 3,
                button.width + 6,
                button.height + 6},
            0.17f,
            10,
            ColorAlpha(accent, 0.07f + pulse * 0.04f));
    }

    // Button background
    DrawRectangleRounded(
        button,
        0.16f,
        10,
        background);

    // Button border
    DrawRectangleRoundedLinesEx(
        button,
        0.16f,
        10,
        selected ? 2.0f : 1.0f,
        border);

    // Selected indicator
    if (selected)
    {
        DrawRectangleRounded(
            (Rectangle){
                button.x + 10,
                button.y + 10,
                4,
                button.height - 20},
            0.5f,
            4,
            accent);

        // Small animated glow
        DrawCircle(
            (int)(button.x + 25),
            (int)(button.y + button.height / 2),
            3.0f + pulse * 1.5f,
            ColorAlpha(accent, 0.45f));
    }

    // Button label
    Font font = GetFontDefault();

    float fontSize = 20.0f;

    Vector2 textSize = MeasureTextEx(
        font,
        label,
        fontSize,
        1.5f);

    DrawTextEx(
        font,
        label,
        (Vector2){
            button.x + (button.width - textSize.x) / 2.0f,
            button.y + (button.height - textSize.y) / 2.0f},
        fontSize,
        1.5f,
        selected ? COLOR_PURE_WHITE : COLOR_SILVER);

    // Right-side indicator
    if (selected)
    {
        DrawText(
            ">",
            (int)(button.x + button.width - 30),
            (int)(button.y + button.height / 2 - 10),
            20,
            accent);
    }
}

// ==================================================
// HEADER
// ==================================================

static void DrawPauseHeader(Rectangle panel, Color accent)
{
    float pulse = GetPausePulse(2.5f);

    DrawCenteredText(
        "SYSTEM CONTROL",
        panel.y + 48.0f,
        12.0f,
        3.0f,
        ColorAlpha(accent, 0.65f + pulse * 0.35f));

    DrawCenteredText(
        "PAUSED",
        panel.y + 82.0f,
        46.0f,
        3.0f,
        COLOR_PURE_WHITE);

    DrawCenteredText(
        "YOUR GAME IS TEMPORARILY SUSPENDED",
        panel.y + 143.0f,
        10.0f,
        1.5f,
        COLOR_SILVER);

    // Separator
    DrawRectangle(
        (int)(panel.x + 65),
        (int)(panel.y + 183),
        (int)(panel.width - 130),
        1,
        ColorAlpha(accent, 0.30f));

    // Small separator decoration
    DrawRectangle(
        (int)(panel.x + panel.width / 2 - 15),
        (int)(panel.y + 181),
        30,
        3,
        accent);
}

// ==================================================
// MAIN PAUSE SCREEN
// ==================================================

void DrawPauseScreen(
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *hTexture,
    const Texture2D *nTexture,
    const Texture2D *gTexture)
{
    // Compatibility with the existing function signature.
    // The new pause background does not use images.
    (void)bgTexture;
    (void)hTexture;
    (void)nTexture;
    (void)gTexture;

    int width = GetScreenWidth();
    int height = GetScreenHeight();

    Color accent = GetPauseAccent(currentScreen);
    Color secondary = GetPauseSecondary(currentScreen);

    // Background
    DrawPauseBackground(currentScreen);
    DrawPauseDecorations(currentScreen);
    DrawPauseParticles(currentScreen);

    // Responsive panel dimensions
    float panelWidth = fminf(520.0f, (float)width * 0.85f);
    float panelHeight = fminf(420.0f, (float)height * 0.88f);

    if (panelHeight < 350.0f)
        panelHeight = 350.0f;

    if (panelWidth < 300.0f)
        panelWidth = 300.0f;

    Rectangle panel = {
        ((float)width - panelWidth) / 2.0f,
        ((float)height - panelHeight) / 2.0f,
        panelWidth,
        panelHeight};

    // Panel
    DrawPausePanel(panel, accent);
    DrawPanelCorners(panel, accent);

    // Header
    DrawPauseHeader(panel, accent);

    // Buttons
    float buttonWidth = panelWidth * 0.72f;
    float buttonHeight = 48.0f;

    float buttonX = panel.x + (panelWidth - buttonWidth) / 2.0f;

    float availableButtonArea = panelHeight - 220.0f;

    float buttonSpacing =
        (availableButtonArea - 3.0f * buttonHeight) / 4.0f;

    if (buttonSpacing < 8.0f)
        buttonSpacing = 8.0f;

    float firstButtonY = panel.y + 205.0f;

    // Resume
    DrawPauseButton(
        (Rectangle){
            buttonX,
            firstButtonY,
            buttonWidth,
            buttonHeight},
        "RESUME GAME",
        accent,
        pauseSelection == 0);

    // Restart
    DrawPauseButton(
        (Rectangle){
            buttonX,
            firstButtonY + buttonHeight + buttonSpacing,
            buttonWidth,
            buttonHeight},
        "RESTART",
        secondary,
        pauseSelection == 1);

    // Main menu
    DrawPauseButton(
        (Rectangle){
            buttonX,
            firstButtonY + 2.0f * (buttonHeight + buttonSpacing),
            buttonWidth,
            buttonHeight},
        "MAIN MENU",
        COLOR_INTERFACE_ORANGE,
        pauseSelection == 2);

    // Footer
    DrawCenteredText(
        "UP / DOWN TO SELECT  -  ENTER TO CONFIRM",
        panel.y + panel.height - 28.0f,
        10.0f,
        1.2f,
        ColorAlpha(COLOR_SILVER, 0.75f));
}
