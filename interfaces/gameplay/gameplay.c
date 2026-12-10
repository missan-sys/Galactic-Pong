#include "gameplay.h"
#include "colors.h"

#include <math.h>
#include <stdio.h>
#include <stdbool.h>

// ==================================================
// CONSTANTS AND ANIMATION HELPERS
// ==================================================

#define PI 3.14159265358979323846f

static float GameTime(void)
{
    return (float)GetTime();
}

static float Pulse(float speed)
{
    return 0.5f + 0.5f * sinf(GameTime() * speed);
}

static float ClampFloat(float value, float min, float max)
{
    if (value < min)
        return min;

    if (value > max)
        return max;

    return value;
}

// ==================================================
// GENERAL SPACE HELPERS
// ==================================================

static void DrawStarField(int width, int height, Color color, int count)
{
    float time = GameTime();

    for (int i = 0; i < count; i++)
    {
        float x = (float)((i * 197 + 31) % width);
        float y = (float)((i * 113 + 67) % height);

        float twinkle = 0.35f +
                        0.65f * (0.5f + 0.5f * sinf(time * 1.5f + i * 0.73f));

        float radius = (i % 17 == 0) ? 2.0f : 1.0f;

        DrawCircleV(
            (Vector2){x, y},
            radius,
            ColorAlpha(color, twinkle));
    }
}

static void DrawNebula(float x, float y, float radius, Color color, float phase)
{
    float time = GameTime();

    float movement = sinf(time * 0.2f + phase) * 14.0f;
    float pulse = 1.0f + sinf(time * 0.3f + phase) * 0.04f;

    DrawCircleGradient(
        (Vector2){(int)(x + movement), (int)y},
        radius * pulse,
        ColorAlpha(color, 0.18f),
        ColorAlpha(color, 0.0f));
}

static void DrawAtmosphere(Color top, Color bottom)
{
    DrawRectangleGradientV(
        0,
        0,
        GetScreenWidth(),
        GetScreenHeight(),
        top,
        bottom);
}

static void DrawPlanet(
    Vector2 position,
    float radius,
    Color mainColor,
    Color shadowColor,
    Color glowColor)
{
    float pulse = 0.95f + Pulse(0.7f) * 0.05f;

    DrawCircleGradient(
        (Vector2){(int)position.x, (int)position.y},
        radius * 2.7f,
        ColorAlpha(glowColor, 0.24f),
        ColorAlpha(glowColor, 0.0f));

    DrawCircleGradient(
        (Vector2){(int)position.x, (int)position.y},
        radius * pulse,
        mainColor,
        shadowColor);

    DrawCircleLines(
        (int)position.x,
        (int)position.y,
        radius,
        ColorAlpha(glowColor, 0.55f));

    DrawCircleLines(
        (int)position.x,
        (int)position.y,
        radius + 4,
        ColorAlpha(glowColor, 0.12f));
}

static void DrawOrbitalRing(
    Vector2 center,
    float radiusX,
    float radiusY,
    float rotation,
    Color color)
{
    const int segments = 100;

    Vector2 previous = {0};

    for (int i = 0; i <= segments; i++)
    {
        float angle = (float)i / segments * 2.0f * PI;

        float x = cosf(angle) * radiusX;
        float y = sinf(angle) * radiusY;

        float rotatedX = x * cosf(rotation) - y * sinf(rotation);
        float rotatedY = x * sinf(rotation) + y * cosf(rotation);

        Vector2 current = {
            center.x + rotatedX,
            center.y + rotatedY};

        if (i > 0)
        {
            DrawLineEx(previous, current, 2.0f, color);
        }

        previous = current;
    }
}

static void DrawSubtleGrid(int width, int height, Color color, int spacing)
{
    for (int x = 0; x < width; x += spacing)
        DrawLine(x, 0, x, height, color);

    for (int y = 0; y < height; y += spacing)
        DrawLine(0, y, width, y, color);
}

// ==================================================
// FUTURISTIC TRAINING ENVIRONMENT
// ==================================================

static void DrawHolographicPanel(
    Rectangle panel,
    Color accent,
    float phase)
{
    float pulse = 0.65f + Pulse(2.0f + phase) * 0.35f;

    DrawRectangleRec(
        panel,
        ColorAlpha(COLOR_SPACE_BLACK, 0.65f));

    DrawRectangleLinesEx(
        panel,
        2.0f,
        ColorAlpha(accent, pulse));

    for (int i = 1; i < 5; i++)
    {
        float y = panel.y + panel.height * i / 5.0f;

        DrawLineEx(
            (Vector2){panel.x + 8, y},
            (Vector2){panel.x + panel.width - 8, y},
            1.0f,
            ColorAlpha(accent, 0.25f));
    }

    float scan = fmodf(
        GameTime() * 55.0f + phase * 30.0f,
        panel.height - 8);

    DrawLineEx(
        (Vector2){panel.x + 5, panel.y + scan + 4},
        (Vector2){panel.x + panel.width - 5, panel.y + scan + 4},
        2.0f,
        ColorAlpha(accent, 0.8f));
}

static void DrawTrainingDrone(
    Vector2 position,
    float scale,
    Color accent,
    float phase)
{
    float time = GameTime() * 1.5f + phase;
    float hover = sinf(time) * 7.0f;

    position.y += hover;

    float rotation = sinf(time * 0.7f) * 0.12f;

    DrawCircleV(
        position,
        24.0f * scale,
        ColorAlpha(accent, 0.10f));

    DrawLineEx(
        (Vector2){position.x - 25 * scale, position.y},
        (Vector2){position.x + 25 * scale, position.y},
        5.0f * scale,
        ColorAlpha(COLOR_SILVER, 0.8f));

    DrawCircleV(
        position,
        12.0f * scale,
        COLOR_SPACE_BLACK);

    DrawCircleLines(
        (int)position.x,
        (int)position.y,
        12.0f * scale,
        accent);

    DrawCircleV(
        position,
        5.0f * scale,
        ColorAlpha(accent, 0.75f + Pulse(5.0f + phase) * 0.25f));

    for (int side = -1; side <= 1; side += 2)
    {
        Vector2 engine = {
            position.x + side * 22.0f * scale,
            position.y + 4.0f * scale};

        DrawCircleV(
            engine,
            4.0f * scale,
            ColorAlpha(accent, 0.7f));

        DrawLineEx(
            engine,
            (Vector2){
                engine.x - side * 10.0f * scale,
                engine.y + 12.0f * scale + sinf(time * 5.0f) * 4.0f},
            2.0f * scale,
            ColorAlpha(accent, 0.35f));
    }

    DrawLineEx(
        position,
        (Vector2){
            position.x + cosf(rotation) * 18.0f * scale,
            position.y - 18.0f * scale},
        2.0f * scale,
        accent);
}

static void DrawTrainingRadar(
    Vector2 center,
    float radius,
    Color accent)
{
    float time = GameTime();

    for (int i = 1; i <= 3; i++)
    {
        DrawCircleLines(
            (int)center.x,
            (int)center.y,
            radius * i / 3.0f,
            ColorAlpha(accent, 0.22f));
    }

    DrawLine(
        (int)(center.x - radius),
        (int)center.y,
        (int)(center.x + radius),
        (int)center.y,
        ColorAlpha(accent, 0.20f));

    DrawLine(
        (int)center.x,
        (int)(center.y - radius),
        (int)center.x,
        (int)(center.y + radius),
        ColorAlpha(accent, 0.20f));

    float angle = time * 0.8f;

    Vector2 sweep = {
        center.x + cosf(angle) * radius,
        center.y + sinf(angle) * radius};

    DrawLineEx(
        center,
        sweep,
        3.0f,
        ColorAlpha(accent, 0.85f));

    DrawCircleV(sweep, 4.0f, accent);

    for (int i = 0; i < 4; i++)
    {
        float targetAngle = i * 1.7f + 0.5f;
        float targetRadius = radius * (0.25f + i * 0.16f);

        Vector2 target = {
            center.x + cosf(targetAngle) * targetRadius,
            center.y + sinf(targetAngle) * targetRadius};

        float visibility = 0.35f + Pulse(2.5f + i) * 0.65f;

        DrawCircleV(
            target,
            3.0f,
            ColorAlpha(accent, visibility));
    }
}

// ==================================================
// BATTLEFIELD ANIMATIONS
// ==================================================

static void DrawBattleShip(
    Vector2 position,
    float scale,
    Color hullColor,
    float phase,
    bool large)
{
    float time = GameTime();

    position.y += sinf(time * 0.8f + phase) * 5.0f;

    float size = large ? 1.35f : 1.0f;

    float w = 25.0f * scale * size;
    float h = 12.0f * scale * size;

    DrawCircleGradient(
        (Vector2){(int)(position.x - w), (int)position.y},
        h * 1.8f,
        ColorAlpha(COLOR_INTERFACE_ORANGE, 0.30f),
        ColorAlpha(COLOR_INTERFACE_ORANGE, 0.0f));

    DrawTriangle(
        (Vector2){position.x + w, position.y},
        (Vector2){position.x - w, position.y - h},
        (Vector2){position.x - w, position.y + h},
        hullColor);

    DrawCircleV(
        (Vector2){
            position.x + 3.0f * scale,
            position.y},
        3.5f * scale,
        ColorAlpha(COLOR_NEON_CYAN, 0.8f));

    DrawLineEx(
        (Vector2){position.x - w, position.y},
        (Vector2){position.x - w - 15.0f * scale, position.y},
        2.0f * scale,
        ColorAlpha(COLOR_STELLAR_GOLD, 0.8f));
}

static void DrawSpaceExplosion(
    Vector2 center,
    float size,
    float phase)
{
    float cycle = fmodf(GameTime() * 0.8f + phase, 1.0f);

    if (cycle > 0.48f)
        return;

    float progress = cycle / 0.48f;
    float radius = size * (0.15f + progress * 0.85f);
    float alpha = 1.0f - progress;

    DrawCircleGradient(
        (Vector2){(int)center.x, (int)center.y},
        radius * 1.8f,
        ColorAlpha(COLOR_INTERFACE_ORANGE, alpha * 0.35f),
        ColorAlpha(COLOR_INTERFACE_ORANGE, 0.0f));

    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        radius,
        ColorAlpha(COLOR_STELLAR_GOLD, alpha));

    DrawCircleV(
        center,
        size * 0.18f * alpha,
        ColorAlpha(COLOR_PURE_WHITE, alpha));

    for (int i = 0; i < 8; i++)
    {
        float angle = i * (2.0f * PI / 8.0f);
        float distance = radius * (0.5f + 0.5f * progress);

        Vector2 fragment = {
            center.x + cosf(angle) * distance,
            center.y + sinf(angle) * distance};

        DrawCircleV(
            fragment,
            2.5f * (1.0f - progress),
            ColorAlpha(COLOR_STELLAR_GOLD, alpha));
    }
}

// ==================================================
// ALIEN CREATURES
// ==================================================

static void DrawAlienMonster(
    Vector2 center,
    float scale,
    Color bodyColor,
    Color eyeColor,
    float phase)
{
    float time = GameTime();

    float breathing = 1.0f + sinf(time * 1.8f + phase) * 0.045f;
    float bodyRadius = 39.0f * scale * breathing;
    float hover = sinf(time * 1.2f + phase) * 8.0f;

    center.y += hover;

    DrawCircleGradient(
        (Vector2){(int)center.x, (int)center.y},
        bodyRadius * 2.2f,
        ColorAlpha(bodyColor, 0.17f),
        ColorAlpha(bodyColor, 0.0f));

    // Animated tentacles
    for (int i = 0; i < 6; i++)
    {
        float angle = i * (2.0f * PI / 6.0f) + phase;

        Vector2 previous = {
            center.x + cosf(angle) * bodyRadius * 0.65f,
            center.y + sinf(angle) * bodyRadius * 0.65f};

        for (int j = 1; j <= 5; j++)
        {
            float progress = j / 5.0f;

            float wave = sinf(
                             time * 2.5f + phase + i + progress * 3.0f) *
                         12.0f * scale;

            Vector2 current = {
                center.x + cosf(angle) * (bodyRadius + progress * 35.0f * scale) - sinf(angle) * wave,

                center.y + sinf(angle) * (bodyRadius + progress * 35.0f * scale) + cosf(angle) * wave};

            DrawLineEx(
                previous,
                current,
                (5.0f - progress * 3.0f) * scale,
                ColorAlpha(bodyColor, 0.85f));

            previous = current;
        }

        DrawCircleV(
            previous,
            3.0f * scale,
            ColorAlpha(eyeColor, 0.7f));
    }

    // Main body
    DrawCircleGradient(
        (Vector2){(int)center.x, (int)center.y},
        bodyRadius,
        bodyColor,
        COLOR_SPACE_BLACK);

    DrawCircleLines(
        (int)center.x,
        (int)center.y,
        bodyRadius,
        ColorAlpha(eyeColor, 0.65f));

    DrawCircleV(
        (Vector2){
            center.x,
            center.y - bodyRadius * 0.25f},
        bodyRadius * 0.22f,
        ColorAlpha(eyeColor, 0.18f));

    // Eyes
    float eyeOffset = bodyRadius * 0.35f;

    for (int side = -1; side <= 1; side += 2)
    {
        Vector2 eye = {
            center.x + side * eyeOffset,
            center.y - bodyRadius * 0.10f};

        DrawCircleV(
            eye,
            9.0f * scale,
            ColorAlpha(eyeColor, 0.25f));

        DrawCircleV(
            eye,
            5.0f * scale,
            eyeColor);

        DrawCircleV(
            (Vector2){
                eye.x - 1.5f * scale,
                eye.y - 1.5f * scale},
            1.8f * scale,
            COLOR_PURE_WHITE);
    }

    // Mouth
    DrawLineEx(
        (Vector2){
            center.x - 10.0f * scale,
            center.y + bodyRadius * 0.38f},
        (Vector2){
            center.x + 10.0f * scale,
            center.y + bodyRadius * 0.38f},
        2.0f * scale,
        ColorAlpha(COLOR_PLASMA_RED, 0.8f));
}

// ==================================================
// 01 - TRAINING ENVIRONMENT
// ==================================================

static void DrawTrainingBackground(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    ClearBackground(COLOR_DEEP_SPACE);

    DrawAtmosphere(
        (Color){3, 30, 35, 255},
        (Color){2, 8, 23, 255});

    DrawNebula(
        width * 0.12f,
        height * 0.45f,
        height * 0.65f,
        COLOR_COSMIC_GREEN,
        0.0f);

    DrawNebula(
        width * 0.85f,
        height * 0.30f,
        height * 0.55f,
        COLOR_NEON_CYAN,
        2.0f);

    Vector2 planet = {
        width * 0.12f,
        height * 0.83f};

    DrawPlanet(
        planet,
        height * 0.14f,
        COLOR_COSMIC_GREEN,
        COLOR_DEEP_SPACE,
        COLOR_NEON_CYAN);

    DrawOrbitalRing(
        planet,
        height * 0.21f,
        height * 0.055f,
        -0.25f,
        ColorAlpha(COLOR_NEON_CYAN, 0.45f));

    DrawSubtleGrid(
        width,
        height,
        ColorAlpha(COLOR_NEON_CYAN, 0.055f),
        70);

    float centerX = width * 0.50f;
    float centerY = height * 0.50f;

    DrawCircleLines(
        (int)centerX,
        (int)centerY,
        height * 0.32f,
        ColorAlpha(COLOR_COSMIC_GREEN, 0.12f));

    DrawCircleLines(
        (int)centerX,
        (int)centerY,
        height * 0.38f,
        ColorAlpha(COLOR_NEON_CYAN, 0.07f));

    for (int i = 0; i < 16; i++)
    {
        float angle = GameTime() * 0.15f + i * (2.0f * PI / 16.0f);
        float radius = height * 0.34f;

        Vector2 point = {
            centerX + cosf(angle) * radius,
            centerY + sinf(angle) * radius};

        DrawCircleV(
            point,
            2.0f + Pulse(2.0f + i * 0.1f),
            ColorAlpha(COLOR_NEON_CYAN, 0.65f));
    }

    // Holographic training base
    DrawHolographicPanel(
        (Rectangle){
            width * 0.035f,
            height * 0.25f,
            width * 0.13f,
            height * 0.25f},
        COLOR_NEON_CYAN,
        0.0f);

    DrawHolographicPanel(
        (Rectangle){
            width * 0.83f,
            height * 0.25f,
            width * 0.13f,
            height * 0.25f},
        COLOR_COSMIC_GREEN,
        2.0f);

    // Radar
    DrawTrainingRadar(
        (Vector2){width * 0.90f, height * 0.76f},
        height * 0.10f,
        COLOR_NEON_CYAN);

    // Training drones
    DrawTrainingDrone(
        (Vector2){width * 0.22f, height * 0.30f},
        0.85f,
        COLOR_NEON_CYAN,
        0.0f);

    DrawTrainingDrone(
        (Vector2){width * 0.75f, height * 0.68f},
        0.65f,
        COLOR_COSMIC_GREEN,
        2.0f);

    DrawTrainingDrone(
        (Vector2){width * 0.34f, height * 0.78f},
        0.55f,
        COLOR_NEON_BLUE,
        4.0f);

    DrawStarField(width, height, COLOR_ICE_CYAN, 110);
}

// ==================================================
// 02 - BATTLEFIELD ENVIRONMENT
// ==================================================

static void DrawBattleBackground(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    ClearBackground(COLOR_SPACE_BLACK);

    DrawAtmosphere(
        (Color){43, 20, 9, 255},
        (Color){9, 5, 17, 255});

    DrawNebula(
        width * 0.50f,
        height * 0.18f,
        height * 0.65f,
        COLOR_STELLAR_GOLD,
        0.5f);

    DrawNebula(
        width * 0.12f,
        height * 0.78f,
        height * 0.50f,
        COLOR_INTERFACE_ORANGE,
        1.5f);

    DrawNebula(
        width * 0.88f,
        height * 0.75f,
        height * 0.55f,
        COLOR_PLASMA_RED,
        2.5f);

    // Distant sun
    Vector2 sun = {
        width * 0.50f,
        height * 0.12f};

    float sunRadius = height * 0.075f;

    DrawCircleGradient(
        (Vector2){(int)sun.x, (int)sun.y},
        sunRadius * 4.5f,
        ColorAlpha(COLOR_STELLAR_GOLD, 0.22f),
        ColorAlpha(COLOR_STELLAR_GOLD, 0.0f));

    DrawCircleGradient(
        (Vector2){(int)sun.x, (int)sun.y},
        sunRadius,
        COLOR_STELLAR_GOLD,
        COLOR_INTERFACE_ORANGE);

    DrawCircleLines(
        (int)sun.x,
        (int)sun.y,
        sunRadius,
        ColorAlpha(COLOR_PURE_WHITE, 0.35f));

    // Distant fleet
    for (int i = 0; i < 8; i++)
    {
        float x = width * (0.12f + i * 0.11f);

        float y = height * 0.29f +
                  sinf(GameTime() * 0.4f + i) * 8.0f;

        float size = 8.0f + (i % 3) * 3.0f;

        DrawTriangle(
            (Vector2){x + size, y},
            (Vector2){x - size, y - size * 0.45f},
            (Vector2){x - size, y + size * 0.45f},
            ColorAlpha(COLOR_SILVER, 0.65f));

        DrawLineEx(
            (Vector2){x - size, y},
            (Vector2){x - size * 2.5f, y},
            2.0f,
            ColorAlpha(COLOR_INTERFACE_ORANGE, 0.45f));
    }

    // Animated battleships
    DrawBattleShip(
        (Vector2){width * 0.12f, height * 0.42f},
        1.5f,
        COLOR_SILVER,
        0.0f,
        true);

    DrawBattleShip(
        (Vector2){width * 0.84f, height * 0.53f},
        1.2f,
        COLOR_INTERFACE_ORANGE,
        2.0f,
        true);

    DrawBattleShip(
        (Vector2){width * 0.25f, height * 0.82f},
        0.8f,
        COLOR_STELLAR_GOLD,
        4.0f,
        false);

    DrawBattleShip(
        (Vector2){width * 0.72f, height * 0.18f},
        0.75f,
        COLOR_SILVER,
        5.0f,
        false);

    // Explosions
    DrawSpaceExplosion(
        (Vector2){width * 0.20f, height * 0.55f},
        height * 0.075f,
        0.0f);

    DrawSpaceExplosion(
        (Vector2){width * 0.78f, height * 0.37f},
        height * 0.095f,
        0.45f);

    DrawSpaceExplosion(
        (Vector2){width * 0.58f, height * 0.78f},
        height * 0.065f,
        0.75f);

    // Energy trails
    for (int i = 0; i < 20; i++)
    {
        float progress = fmodf(
            GameTime() * (0.035f + i * 0.003f) + i * 0.13f,
            1.0f);

        float x = progress * width;
        float y = height * (0.12f + (i % 7) * 0.12f);

        DrawLineEx(
            (Vector2){x, y},
            (Vector2){x - 32.0f, y + 5.0f},
            1.5f,
            ColorAlpha(COLOR_STELLAR_GOLD, 0.48f));
    }

    DrawStarField(width, height, COLOR_STELLAR_GOLD, 120);
}

// ==================================================
// 03 - APOCALYPTIC ENVIRONMENT
// ==================================================

static void DrawApocalypticBackground(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    ClearBackground(COLOR_SPACE_BLACK);

    DrawAtmosphere(
        (Color){37, 5, 17, 255},
        (Color){5, 2, 12, 255});

    DrawNebula(
        width * 0.88f,
        height * 0.35f,
        height * 0.72f,
        COLOR_PLASMA_RED,
        0.0f);

    DrawNebula(
        width * 0.22f,
        height * 0.80f,
        height * 0.50f,
        COLOR_INTERFACE_ORANGE,
        2.0f);

    // Destroyed planet
    Vector2 planet = {
        width * 0.87f,
        height * 0.22f};

    float radius = height * 0.14f;

    DrawPlanet(
        planet,
        radius,
        COLOR_PLASMA_RED,
        COLOR_SPACE_BLACK,
        COLOR_INTERFACE_ORANGE);

    DrawOrbitalRing(
        planet,
        radius * 1.7f,
        radius * 0.45f,
        -0.35f,
        ColorAlpha(COLOR_INTERFACE_ORANGE, 0.38f));

    // Planet cracks
    for (int i = 0; i < 10; i++)
    {
        float angle = i * 0.72f;

        Vector2 start = {
            planet.x + cosf(angle) * radius * 0.12f,
            planet.y + sinf(angle) * radius * 0.12f};

        Vector2 middle = {
            planet.x + cosf(angle + 0.15f) * radius * 0.55f,
            planet.y + sinf(angle + 0.15f) * radius * 0.55f};

        Vector2 end = {
            planet.x + cosf(angle - 0.08f) * radius * 0.88f,
            planet.y + sinf(angle - 0.08f) * radius * 0.88f};

        DrawLineEx(
            start,
            middle,
            2.0f,
            ColorAlpha(COLOR_STELLAR_GOLD, 0.8f));

        DrawLineEx(
            middle,
            end,
            1.5f,
            ColorAlpha(COLOR_INTERFACE_ORANGE, 0.7f));
    }

    // Asteroids and debris
    for (int i = 0; i < 45; i++)
    {
        float x = (float)((i * 173 + 91) % width);
        float y = (float)((i * 83 + 47) % height);

        x += sinf(GameTime() * 0.15f + i) * 8.0f;
        y += cosf(GameTime() * 0.12f + i) * 5.0f;

        float size = 2.0f + (i % 5) * 1.8f;

        DrawPoly(
            (Vector2){x, y},
            6,
            size,
            i * 17.0f + GameTime() * 2.0f,
            ColorAlpha(COLOR_NEBULA_GRAY, 0.75f));
    }

    // Alien infestation
    DrawAlienMonster(
        (Vector2){width * 0.12f, height * 0.47f},
        1.25f,
        COLOR_COSMIC_PURPLE,
        COLOR_PLASMA_RED,
        0.0f);

    DrawAlienMonster(
        (Vector2){width * 0.88f, height * 0.57f},
        1.05f,
        COLOR_PLASMA_RED,
        COLOR_STELLAR_GOLD,
        2.0f);

    DrawAlienMonster(
        (Vector2){width * 0.48f, height * 0.12f},
        0.48f,
        COLOR_NEBULA_GRAY,
        COLOR_PLASMA_RED,
        4.0f);

    // Red energy trails
    for (int i = 0; i < 14; i++)
    {
        float x = fmodf(
            GameTime() * (35.0f + i * 7.0f) + i * 125.0f,
            (float)width);

        float y = height * (0.12f + (i % 6) * 0.14f);

        DrawLineEx(
            (Vector2){x, y},
            (Vector2){x - 38.0f, y + 12.0f},
            2.0f,
            ColorAlpha(COLOR_PLASMA_RED, 0.55f));
    }

    DrawStarField(width, height, COLOR_INTERFACE_ORANGE, 130);
}

// ==================================================
// 04 - CREATIVE MULTIPLAYER ENVIRONMENT
// ==================================================

static void DrawCreativeBackground(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    ClearBackground(COLOR_DEEP_SPACE);

    DrawAtmosphere(
        (Color){24, 9, 53, 255},
        (Color){3, 7, 30, 255});

    DrawNebula(
        width * 0.18f,
        height * 0.28f,
        height * 0.58f,
        COLOR_COSMIC_PURPLE,
        0.0f);

    DrawNebula(
        width * 0.82f,
        height * 0.72f,
        height * 0.58f,
        COLOR_NEON_CYAN,
        1.5f);

    DrawNebula(
        width * 0.50f,
        height * 0.50f,
        height * 0.42f,
        COLOR_NEON_BLUE,
        2.5f);

    Color planetColors[4] = {
        COLOR_COSMIC_PURPLE,
        COLOR_NEON_CYAN,
        COLOR_INTERFACE_ORANGE,
        COLOR_NEON_BLUE};

    for (int i = 0; i < 4; i++)
    {
        float x = width * (0.13f + i * 0.24f);
        float y = height * (0.22f + (i % 2) * 0.52f);

        float radius = height * (0.025f + (i % 2) * 0.012f);

        y += sinf(GameTime() * 0.8f + i) * 12.0f;

        DrawPlanet(
            (Vector2){x, y},
            radius,
            planetColors[i],
            COLOR_DEEP_SPACE,
            planetColors[i]);

        DrawOrbitalRing(
            (Vector2){x, y},
            radius * 1.8f,
            radius * 0.55f,
            GameTime() * 0.2f + i,
            ColorAlpha(planetColors[i], 0.45f));
    }

    // Floating geometric particles
    for (int i = 0; i < 25; i++)
    {
        float x = (float)((i * 137 + 71) % width);
        float y = (float)((i * 97 + 41) % height);

        float rotation = GameTime() * 20.0f + i * 15.0f;
        float size = 4.0f + (i % 4) * 2.0f;

        DrawPoly(
            (Vector2){x, y},
            4,
            size,
            rotation,
            ColorAlpha(planetColors[i % 4], 0.65f));
    }

    DrawSubtleGrid(
        width,
        height,
        ColorAlpha(COLOR_NEON_CYAN, 0.045f),
        80);

    DrawStarField(width, height, COLOR_PURE_WHITE, 150);
}

// ==================================================
// BACKGROUND SELECTOR
// ==================================================

void DrawBackground(
    GameScreen screen,
    const Texture2D *bg,
    const Texture2D *h,
    const Texture2D *n,
    const Texture2D *g)
{
    (void)bg;
    (void)h;
    (void)n;
    (void)g;

    switch (screen)
    {
    case GAMEPLAYF:
        DrawTrainingBackground();
        break;

    case GAMEPLAYM:
        DrawBattleBackground();
        break;

    case GAMEPLAYD:
        DrawApocalypticBackground();
        break;

    case GAMEPLAYMUL:
        DrawCreativeBackground();
        break;

    default:
        ClearBackground(COLOR_DEEP_SPACE);
        break;
    }
}

// ==================================================
// ARENA
// ==================================================

static void DrawArenaGlow(Rectangle arena, Color color)
{
    DrawRectangleLinesEx(
        (Rectangle){
            arena.x - 8,
            arena.y - 8,
            arena.width + 16,
            arena.height + 16},
        8,
        ColorAlpha(color, 0.035f));

    DrawRectangleLinesEx(
        (Rectangle){
            arena.x - 3,
            arena.y - 3,
            arena.width + 6,
            arena.height + 6},
        3,
        ColorAlpha(color, 0.12f));
}

static void DrawThemedCourt(
    const GameState *state,
    GameScreen screen)
{
    Rectangle arena = state->playableBorder;

    Color accent;
    Color secondary;

    switch (screen)
    {
    case GAMEPLAYF:
        accent = COLOR_COSMIC_GREEN;
        secondary = COLOR_NEON_CYAN;
        break;

    case GAMEPLAYM:
        accent = COLOR_STELLAR_GOLD;
        secondary = COLOR_INTERFACE_ORANGE;
        break;

    case GAMEPLAYD:
        accent = COLOR_PLASMA_RED;
        secondary = COLOR_INTERFACE_ORANGE;
        break;

    case GAMEPLAYMUL:
        accent = COLOR_COSMIC_PURPLE;
        secondary = COLOR_NEON_CYAN;
        break;

    default:
        accent = COLOR_NEON_CYAN;
        secondary = COLOR_NEON_BLUE;
        break;
    }

    float pulse = 0.75f + Pulse(3.5f) * 0.25f;

    DrawArenaGlow(arena, accent);

    DrawRectangleRec(
        arena,
        ColorAlpha(COLOR_SPACE_BLACK, 0.58f));

    DrawRectangleGradientV(
        (int)arena.x,
        (int)arena.y,
        (int)arena.width,
        (int)arena.height,
        ColorAlpha(accent, 0.035f),
        ColorAlpha(COLOR_SPACE_BLACK, 0.12f));

    DrawRectangleLinesEx(
        arena,
        2.5f,
        ColorAlpha(accent, 0.90f));

    DrawRectangleLinesEx(
        (Rectangle){
            arena.x + 7,
            arena.y + 7,
            arena.width - 14,
            arena.height - 14},
        1,
        ColorAlpha(secondary, 0.25f));

    float centerX = arena.x + arena.width / 2.0f;
    float centerY = arena.y + arena.height / 2.0f;

    DrawLineEx(
        (Vector2){centerX, arena.y + 12},
        (Vector2){centerX, arena.y + arena.height - 12},
        2.0f,
        ColorAlpha(secondary, pulse * 0.70f));

    DrawCircleLines(
        (int)centerX,
        (int)centerY,
        arena.height * 0.12f,
        ColorAlpha(accent, 0.42f));

    DrawCircleLines(
        (int)centerX,
        (int)centerY,
        arena.height * 0.12f - 7,
        ColorAlpha(secondary, 0.20f));

    DrawCircleV(
        (Vector2){centerX, centerY},
        3.0f,
        ColorAlpha(accent, 0.80f));

    float cornerSize = 22.0f;

    Vector2 corners[4] = {
        {arena.x, arena.y},
        {arena.x + arena.width, arena.y},
        {arena.x, arena.y + arena.height},
        {arena.x + arena.width, arena.y + arena.height}};

    for (int i = 0; i < 4; i++)
    {
        float dx = (i % 2 == 0) ? 1.0f : -1.0f;
        float dy = (i < 2) ? 1.0f : -1.0f;

        DrawLineEx(
            corners[i],
            (Vector2){
                corners[i].x + dx * cornerSize,
                corners[i].y},
            3.0f,
            accent);

        DrawLineEx(
            corners[i],
            (Vector2){
                corners[i].x,
                corners[i].y + dy * cornerSize},
            3.0f,
            accent);
    }
}

void DrawCourtAndBorders(const GameState *state)
{
    DrawThemedCourt(state, GAMEPLAYF);
}

// ==================================================
// SCORE HUD
// ==================================================

static void DrawScorePanel(
    Rectangle panel,
    const char *label,
    const char *score,
    Color accent)
{
    float pulse = 0.85f + Pulse(2.5f) * 0.15f;

    // Main panel
    DrawRectangleRounded(
        panel,
        0.18f,
        10,
        ColorAlpha(COLOR_INTERFACE_PANEL, 0.94f));

    // Rounded outline with custom thickness (Raylib 6.2)
    DrawRectangleRoundedLinesEx(
        panel,
        0.18f,
        10,
        2.0f,
        ColorAlpha(accent, 0.78f));

    // Accent bar
    DrawRectangleRounded(
        (Rectangle){
            panel.x + 10,
            panel.y + 10,
            4,
            panel.height - 20},
        0.5f,
        4,
        accent);

    // Player label
    DrawTextEx(
        GetFontDefault(),
        label,
        (Vector2){
            panel.x + 25,
            panel.y + 10},
        13,
        1.0f,
        ColorAlpha(COLOR_SILVER, 0.85f));

    // Score
    float fontSize = ClampFloat(
        panel.height * 0.55f,
        25.0f,
        60.0f);

    DrawTextEx(
        GetFontDefault(),
        score,
        (Vector2){
            panel.x + 25,
            panel.y + panel.height * 0.34f},
        fontSize,
        2.0f,
        ColorAlpha(accent, pulse));
}
static void DrawThemedScore(
    const GameState *state,
    GameScreen screen)
{
    char leftScore[8];
    char rightScore[8];

    snprintf(leftScore, sizeof(leftScore), "%02d", state->leftScore);
    snprintf(rightScore, sizeof(rightScore), "%02d", state->rightScore);

    Color leftColor;
    Color rightColor;

    switch (screen)
    {
    case GAMEPLAYF:
        leftColor = COLOR_COSMIC_GREEN;
        rightColor = COLOR_NEON_CYAN;
        break;

    case GAMEPLAYM:
        leftColor = COLOR_STELLAR_GOLD;
        rightColor = COLOR_INTERFACE_ORANGE;
        break;

    case GAMEPLAYD:
        leftColor = COLOR_PLASMA_RED;
        rightColor = COLOR_STELLAR_GOLD;
        break;

    case GAMEPLAYMUL:
        leftColor = COLOR_NEON_CYAN;
        rightColor = COLOR_COSMIC_PURPLE;
        break;

    default:
        leftColor = COLOR_NEON_CYAN;
        rightColor = COLOR_COSMIC_PURPLE;
        break;
    }

    float centerX = state->screen.width / 2.0f;
    float y = state->screen.height * 0.035f;

    float panelWidth = ClampFloat(
        state->screen.width * 0.105f,
        105.0f,
        150.0f);

    float panelHeight = ClampFloat(
        state->screen.height * 0.105f,
        65.0f,
        88.0f);

    Rectangle leftPanel = {
        centerX - panelWidth - 38.0f,
        y,
        panelWidth,
        panelHeight};

    Rectangle rightPanel = {
        centerX + 38.0f,
        y,
        panelWidth,
        panelHeight};

    DrawScorePanel(leftPanel, "PLAYER 01", leftScore, leftColor);
    DrawScorePanel(rightPanel, "PLAYER 02", rightScore, rightColor);

    DrawCircle(
        (int)centerX,
        (int)(y + panelHeight * 0.52f),
        19,
        ColorAlpha(COLOR_SPACE_BLACK, 0.85f));

    DrawCircleLines(
        (int)centerX,
        (int)(y + panelHeight * 0.52f),
        19,
        ColorAlpha(COLOR_SILVER, 0.45f));

    DrawTextEx(
        GetFontDefault(),
        "VS",
        (Vector2){
            centerX - 10,
            y + panelHeight * 0.52f - 6},
        13,
        1,
        COLOR_PURE_WHITE);
}

void DrawScore(const GameState *state)
{
    DrawThemedScore(state, GAMEPLAYF);
}

// ==================================================
// BALL
// ==================================================

static void DrawThemedBall(
    Vector2 position,
    float radius,
    Color color)
{
    float pulse = 0.9f + Pulse(7.0f) * 0.1f;

    DrawCircleV(
        position,
        radius * 3.2f * pulse,
        ColorAlpha(color, 0.09f));

    DrawCircleV(
        position,
        radius * 2.1f,
        ColorAlpha(color, 0.17f));

    DrawCircleV(
        position,
        radius * 1.35f,
        ColorAlpha(COLOR_PURE_WHITE, 0.35f));

    DrawCircleV(position, radius, COLOR_PURE_WHITE);
    DrawCircleV(position, radius * 0.52f, color);
}

// ==================================================
// RACKETS
// ==================================================

static void DrawThemedRacket(
    Rectangle racket,
    Color primary,
    Color secondary)
{
    DrawRectangleRounded(
        (Rectangle){
            racket.x - 7,
            racket.y - 7,
            racket.width + 14,
            racket.height + 14},
        0.35f,
        10,
        ColorAlpha(primary, 0.12f));

    DrawRectangleRounded(
        racket,
        0.35f,
        10,
        primary);

    DrawRectangleGradientV(
        (int)racket.x + 3,
        (int)racket.y + 3,
        (int)racket.width - 6,
        (int)racket.height - 6,
        secondary,
        primary);

    DrawRectangleRounded(
        (Rectangle){
            racket.x + racket.width * 0.32f,
            racket.y + racket.height * 0.10f,
            racket.width * 0.36f,
            racket.height * 0.80f},
        0.5f,
        6,
        ColorAlpha(COLOR_PURE_WHITE, 0.25f));
}

static void DrawThemedBallAndRackets(
    const GameState *state,
    GameScreen screen)
{
    Color left;
    Color right;
    Color ball;

    switch (screen)
    {
    case GAMEPLAYF:
        left = COLOR_COSMIC_GREEN;
        right = COLOR_NEON_CYAN;
        ball = COLOR_PURE_WHITE;
        break;

    case GAMEPLAYM:
        left = COLOR_STELLAR_GOLD;
        right = COLOR_INTERFACE_ORANGE;
        ball = COLOR_STELLAR_GOLD;
        break;

    case GAMEPLAYD:
        left = COLOR_PLASMA_RED;
        right = COLOR_INTERFACE_ORANGE;
        ball = COLOR_STELLAR_GOLD;
        break;

    case GAMEPLAYMUL:
        left = COLOR_NEON_CYAN;
        right = COLOR_COSMIC_PURPLE;
        ball = COLOR_PURE_WHITE;
        break;

    default:
        left = COLOR_NEON_CYAN;
        right = COLOR_COSMIC_PURPLE;
        ball = COLOR_PURE_WHITE;
        break;
    }

    DrawThemedRacket(state->leftRacket, left, COLOR_NEON_BLUE);
    DrawThemedRacket(state->rightRacket, right, COLOR_INTERFACE_PURPLE);

    DrawThemedBall(
        state->ball,
        (float)state->ballradius,
        ball);
}

void DrawBallAndRackets(const GameState *state)
{
    DrawThemedBallAndRackets(state, GAMEPLAYF);
}

// ==================================================
// OBSTACLES
// ==================================================

static void DrawEnergyObstacle(
    Rectangle obstacle,
    Color color,
    float rotation)
{
    Vector2 center = {
        obstacle.x + obstacle.width / 2.0f,
        obstacle.y + obstacle.height / 2.0f};

    DrawRectanglePro(
        (Rectangle){
            center.x,
            center.y,
            obstacle.width + 14,
            obstacle.height + 14},
        (Vector2){
            (obstacle.width + 14) / 2,
            (obstacle.height + 14) / 2},
        rotation,
        ColorAlpha(color, 0.12f));

    DrawRectanglePro(
        (Rectangle){
            center.x,
            center.y,
            obstacle.width,
            obstacle.height},
        (Vector2){
            obstacle.width / 2,
            obstacle.height / 2},
        rotation,
        ColorAlpha(color, 0.82f));

    DrawRectangleLinesEx(
        (Rectangle){
            center.x - obstacle.width / 2,
            center.y - obstacle.height / 2,
            obstacle.width,
            obstacle.height},
        2,
        color);
}

void DrawObstacles(const GameState *state, GameScreen screen)
{
    if (screen == GAMEPLAYM || screen == GAMEPLAYD)
    {
        float pulse = 0.75f + Pulse(5.0f) * 0.25f;

        DrawEnergyObstacle(
            state->OBC,
            ColorAlpha(COLOR_PLASMA_RED, pulse),
            0);
    }

    if (screen == GAMEPLAYD)
    {
        DrawEnergyObstacle(
            state->OBCT,
            COLOR_LASER_GREEN,
            GameTime() * 50.0f);
    }

    // Original teleportation coordinates preserved.
    if (screen == GAMEPLAYM)
    {
        DrawCircleGradient(
            (Vector2){1175, 900},
            48,
            ColorAlpha(COLOR_INTERFACE_ORANGE, 0.32f),
            ColorAlpha(COLOR_INTERFACE_ORANGE, 0.0f));

        DrawCircleLines(
            1175, 900, 23,
            ColorAlpha(COLOR_INTERFACE_ORANGE, 0.75f));

        DrawCircle(
            1175, 900, 13,
            COLOR_INTERFACE_ORANGE);

        DrawCircleGradient(
            (Vector2){1175, 150},
            48,
            ColorAlpha(COLOR_STELLAR_GOLD, 0.32f),
            ColorAlpha(COLOR_STELLAR_GOLD, 0.0f));

        DrawCircleLines(
            1175, 150, 23,
            ColorAlpha(COLOR_STELLAR_GOLD, 0.75f));

        DrawCircle(
            1175, 150, 13,
            COLOR_STELLAR_GOLD);
    }
}

// ==================================================
// COMPLETE GAMEPLAY SCREEN
// ==================================================

void DrawGameScreen(
    const GameState *state,
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *hTexture,
    const Texture2D *nTexture,
    const Texture2D *gTexture)
{
    DrawBackground(
        currentScreen,
        bgTexture,
        hTexture,
        nTexture,
        gTexture);

    DrawThemedCourt(state, currentScreen);
    DrawThemedScore(state, currentScreen);
    DrawThemedBallAndRackets(state, currentScreen);
    DrawObstacles(state, currentScreen);

    DrawTextEx(
        GetFontDefault(),
        TextFormat("%d FPS", GetFPS()),
        (Vector2){22, 18},
        15,
        1,
        ColorAlpha(COLOR_STARLIGHT, 0.65f));
}
