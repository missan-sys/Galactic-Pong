#include "level_selection.h"
#include "colors.h"

#include <math.h>
#include <stdbool.h>

#define PI 3.14159265358979323846f

// ==================================================
// GENERAL HELPERS
// ==================================================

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

static void DrawTextGlow(const char *text, Vector2 position,
                         float fontSize, float spacing,
                         Color color)
{
    DrawTextEx(GetFontDefault(), text,
               (Vector2){position.x + 2, position.y + 2},
               fontSize, spacing,
               ColorAlpha(color, 90.0f / 255.0f));

    DrawTextEx(GetFontDefault(), text, position,
               fontSize, spacing, color);
}

// ==================================================
// THREE GALACTIC TERRITORIES
// ==================================================

// --------------------------------------------------
// GALAXY ATMOSPHERE
// --------------------------------------------------

static void DrawGalaxyAtmosphere(int width, int height)
{
    float time = (float)GetTime();

    // Deep space base
    DrawRectangleGradientV(
        0, 0, width, height,
        (Color){2, 5, 17, 255},
        (Color){5, 8, 23, 255});

    // LEFT: green territory
    DrawCircleGradient(
        (Vector2){(int)(width * 0.08f + sinf(time * 0.12f) * 12), (int)(height * 0.48f)},
        height * 0.72f,
        (Color){0, 125, 65, 85},
        (Color){0, 65, 45, 0});

    DrawCircleGradient(
        (Vector2){(int)(width * 0.25f), (int)(height * 0.80f)},
        height * 0.48f,
        (Color){25, 180, 85, 55},
        (Color){10, 75, 45, 0});

    // GREEN -> GOLD transition
    DrawCircleGradient(
        (Vector2){(int)(width * 0.35f), (int)(height * 0.50f)},
        height * 0.55f,
        (Color){105, 125, 30, 45},
        (Color){100, 75, 15, 0});

    // CENTER: golden battlefield
    DrawCircleGradient(
        (Vector2){(int)(width * 0.50f), (int)(height * 0.48f)},
        height * 0.72f,
        (Color){165, 85, 15, 65},
        (Color){100, 45, 10, 0});

    DrawCircleGradient(
        (Vector2){(int)(width * 0.50f), (int)(height * 0.08f)},
        height * 0.42f,
        (Color){255, 160, 25, 45},
        (Color){150, 65, 10, 0});

    // GOLD -> RED transition
    DrawCircleGradient(
        (Vector2){(int)(width * 0.66f), (int)(height * 0.50f)},
        height * 0.55f,
        (Color){190, 75, 20, 45},
        (Color){100, 25, 20, 0});

    // RIGHT: red territory
    DrawCircleGradient(
        (Vector2){(int)(width * 0.96f + cosf(time * 0.10f) * 10), (int)(height * 0.46f)},
        height * 0.72f,
        (Color){155, 12, 35, 90},
        (Color){80, 5, 25, 0});

    DrawCircleGradient(
        (Vector2){(int)(width * 0.80f), (int)(height * 0.88f)},
        height * 0.48f,
        (Color){190, 20, 35, 55},
        (Color){80, 5, 20, 0});
}

// --------------------------------------------------
// GALACTIC NEBULAE
// --------------------------------------------------

static void DrawNebulaCloud(float x, float y,
                            float radius,
                            Color color,
                            float phase)
{
    float time = (float)GetTime();

    float movement = sinf(time * 0.15f + phase) * 8.0f;
    float pulse = 1.0f + sinf(time * 0.25f + phase) * 0.06f;

    Vector2 center = {x + movement, y};

    DrawCircleGradient(
        (Vector2){(int)center.x, (int)center.y},
        radius * pulse,
        ColorAlpha(color, 0.16f),
        ColorAlpha(color, 0.0f));

    DrawCircleGradient(
        (Vector2){(int)(center.x - radius * 0.25f), (int)(center.y + radius * 0.12f)},
        radius * 0.55f,
        ColorAlpha(color, 0.12f),
        ColorAlpha(color, 0.0f));
}

static void DrawGalacticNebulae(int width, int height)
{
    // GREEN TERRITORY
    DrawNebulaCloud(
        width * 0.04f, height * 0.27f,
        height * 0.35f,
        (Color){0, 255, 115, 255}, 0.0f);

    DrawNebulaCloud(
        width * 0.22f, height * 0.70f,
        height * 0.30f,
        (Color){20, 190, 90, 255}, 1.5f);

    // GREEN -> GOLD TRANSITION
    DrawNebulaCloud(
        width * 0.30f, height * 0.30f,
        height * 0.30f,
        (Color){115, 195, 75, 255}, 2.0f);

    DrawNebulaCloud(
        width * 0.36f, height * 0.72f,
        height * 0.28f,
        (Color){180, 165, 45, 255}, 2.5f);

    // GOLDEN TERRITORY
    DrawNebulaCloud(
        width * 0.47f, height * 0.25f,
        height * 0.28f,
        (Color){255, 165, 30, 255}, 0.8f);

    DrawNebulaCloud(
        width * 0.53f, height * 0.78f,
        height * 0.34f,
        (Color){255, 115, 15, 255}, 2.3f);

    DrawNebulaCloud(
        width * 0.60f, height * 0.24f,
        height * 0.26f,
        (Color){255, 205, 55, 255}, 3.0f);

    // GOLD -> RED TRANSITION
    DrawNebulaCloud(
        width * 0.67f, height * 0.32f,
        height * 0.30f,
        (Color){245, 115, 35, 255}, 1.8f);

    DrawNebulaCloud(
        width * 0.72f, height * 0.72f,
        height * 0.28f,
        (Color){220, 65, 40, 255}, 2.8f);

    // RED TERRITORY
    DrawNebulaCloud(
        width * 0.80f, height * 0.28f,
        height * 0.32f,
        (Color){255, 35, 50, 255}, 1.0f);

    DrawNebulaCloud(
        width * 0.93f, height * 0.68f,
        height * 0.39f,
        (Color){185, 5, 35, 255}, 2.5f);

    DrawNebulaCloud(
        width * 0.83f, height * 0.85f,
        height * 0.26f,
        (Color){255, 65, 35, 255}, 3.5f);
}

// --------------------------------------------------
// STARS
// --------------------------------------------------

static void DrawGalaxyStars(int width, int height)
{
    float time = (float)GetTime();

    for (int i = 0; i < 260; i++)
    {
        float x = (float)((i * 197 + 31) % width);
        float y = (float)((i * 113 + 67) % height);

        float pulse = 0.5f +
                      0.5f * sinf(time * (0.8f + (i % 5) * 0.25f) + i);

        float radius = (i % 17 == 0) ? 1.8f : 0.8f;

        Color color;

        if (x < width * 0.33f)
            color = (Color){135, 255, 180, 255};
        else if (x < width * 0.67f)
            color = (Color){255, 225, 160, 255};
        else
            color = (Color){255, 145, 155, 255};

        color.a = (unsigned char)(35 + pulse * 145);

        DrawCircleV((Vector2){x, y}, radius, color);

        if (i % 37 == 0)
        {
            DrawLineEx(
                (Vector2){x - 4, y},
                (Vector2){x + 4, y},
                1.0f, color);

            DrawLineEx(
                (Vector2){x, y - 4},
                (Vector2){x, y + 4},
                1.0f, color);
        }
    }
}

// --------------------------------------------------
// LEFT: TRAINING PLANET
// --------------------------------------------------

static void DrawTrainingPlanet(int width, int height)
{
    float x = width * 0.08f;
    float y = height * 0.43f;
    float radius = height * 0.115f;

    float time = (float)GetTime();

    // Green atmospheric glow
    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 2.7f,
        (Color){0, 255, 110, 65},
        (Color){0, 120, 65, 0});

    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 1.8f,
        (Color){25, 255, 125, 45},
        (Color){0, 100, 50, 0});

    // Planet rings behind the planet
    for (int i = 0; i < 90; i++)
    {
        float a1 = i * 2.0f * PI / 90.0f;
        float a2 = (i + 1) * 2.0f * PI / 90.0f;

        Vector2 p1 = {
            x + cosf(a1) * radius * 1.8f,
            y + sinf(a1) * radius * 0.45f};

        Vector2 p2 = {
            x + cosf(a2) * radius * 1.8f,
            y + sinf(a2) * radius * 0.45f};

        DrawLineEx(
            p1, p2, 1.8f,
            (Color){70, 255, 155, 100});
    }

    // Planet body
    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius,
        (Color){50, 190, 100, 255},
        (Color){3, 35, 30, 255});

    // Dark side
    DrawCircle(
        (int)(x + radius * 0.28f),
        (int)(y + radius * 0.10f),
        radius * 0.78f,
        (Color){2, 35, 27, 190});

    // Surface details
    for (int i = 0; i < 5; i++)
    {
        float offset = (i - 2) * radius * 0.25f;

        float halfWidth = sqrtf(
            fmaxf(0.0f, radius * radius - offset * offset));

        DrawLineEx(
            (Vector2){x - halfWidth * 0.65f, y + offset},
            (Vector2){x + halfWidth * 0.65f, y + offset},
            2.0f,
            (Color){110, 255, 165, 35});
    }

    // Atmosphere outline
    DrawCircleLines(
        (int)x, (int)y, radius,
        (Color){80, 255, 155, 190});

    DrawCircleLines(
        (int)x, (int)y, radius + 4,
        (Color){40, 210, 115, 75});

    // Small orbiting light
    float orbitAngle = time * 0.25f;

    Vector2 satellite = {
        x + cosf(orbitAngle) * radius * 1.65f,
        y + sinf(orbitAngle) * radius * 0.48f};

    DrawCircleGradient(
        (Vector2){(int)satellite.x, (int)satellite.y},
        12,
        (Color){100, 255, 175, 150},
        (Color){100, 255, 175, 0});

    DrawCircleV(satellite, 3.0f, (Color){190, 255, 210, 255});
}

// --------------------------------------------------
// CENTER: BATTLEFIELD SUN
// --------------------------------------------------

static void DrawBattlefieldSun(int width, int height)
{
    float x = width * 0.50f;
    float y = height * 0.10f;
    float radius = height * 0.075f;

    float time = (float)GetTime();

    float pulse = 1.0f + sinf(time * 0.8f) * 0.035f;
    radius *= pulse;

    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 4.5f,
        (Color){255, 135, 15, 50},
        (Color){255, 100, 10, 0});

    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 2.5f,
        (Color){255, 190, 35, 75},
        (Color){255, 110, 10, 0});

    // Solar rays
    for (int i = 0; i < 32; i++)
    {
        float angle = i * 2.0f * PI / 32.0f + time * 0.015f;

        Vector2 start = {
            x + cosf(angle) * radius * 1.15f,
            y + sinf(angle) * radius * 1.15f};

        Vector2 end = {
            x + cosf(angle) * radius * 1.65f,
            y + sinf(angle) * radius * 1.65f};

        DrawLineEx(
            start, end, 1.3f,
            (Color){255, 185, 55, 85});
    }

    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius,
        (Color){255, 240, 160, 255},
        (Color){255, 105, 20, 255});

    DrawCircleLines(
        (int)x, (int)y, radius,
        (Color){255, 210, 95, 190});
}

// --------------------------------------------------
// RIGHT: APOCALYPTIC PLANET
// --------------------------------------------------

static void DrawApocalypsePlanet(int width, int height)
{
    float x = width * 0.94f;
    float y = height * 0.37f;
    float radius = height * 0.17f;

    float time = (float)GetTime();

    // Crimson atmosphere
    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 2.8f,
        (Color){255, 20, 45, 75},
        (Color){150, 0, 25, 0});

    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius * 1.8f,
        (Color){255, 45, 35, 65},
        (Color){130, 5, 20, 0});

    // Broken orbital rings
    for (int i = 0; i < 100; i++)
    {
        if (i > 22 && i < 38)
            continue;

        if (i > 67 && i < 78)
            continue;

        float a1 = i * 2.0f * PI / 100.0f;
        float a2 = (i + 1) * 2.0f * PI / 100.0f;

        Vector2 p1 = {
            x + cosf(a1) * radius * 2.0f,
            y + sinf(a1) * radius * 0.52f};

        Vector2 p2 = {
            x + cosf(a2) * radius * 2.0f,
            y + sinf(a2) * radius * 0.52f};

        DrawLineEx(
            p1, p2, 2.0f,
            (Color){255, 55, 60, 105});
    }

    // Destroyed planet
    DrawCircleGradient(
        (Vector2){(int)x, (int)y},
        radius,
        (Color){135, 25, 40, 255},
        (Color){15, 3, 15, 255});

    // Dark eclipse
    DrawCircle(
        (int)(x + radius * 0.25f),
        (int)(y + radius * 0.12f),
        radius * 0.78f,
        (Color){12, 3, 15, 210});

    // Cracks and lava veins
    for (int i = 0; i < 9; i++)
    {
        float angle = i * 0.72f + 0.4f;

        Vector2 start = {
            x + cosf(angle) * radius * 0.20f,
            y + sinf(angle) * radius * 0.20f};

        Vector2 middle = {
            x + cosf(angle + 0.15f) * radius * 0.52f,
            y + sinf(angle + 0.15f) * radius * 0.52f};

        Vector2 end = {
            x + cosf(angle - 0.08f) * radius * 0.88f,
            y + sinf(angle - 0.08f) * radius * 0.88f};

        DrawLineEx(
            start, middle, 2.2f,
            (Color){255, 65, 30, 130});

        DrawLineEx(
            middle, end, 1.5f,
            (Color){255, 100, 35, 100});
    }

    // Burning atmosphere edge
    DrawCircleLines(
        (int)x, (int)y, radius,
        (Color){255, 60, 65, 190});

    DrawCircleLines(
        (int)x, (int)y, radius + 4,
        (Color){210, 25, 45, 95});

    // Small moving lava flare
    float flareX = x - radius * 0.45f;
    float flareY = y + sinf(time * 1.2f) * radius * 0.25f;

    DrawCircleGradient(
        (Vector2){(int)flareX, (int)flareY},
        radius * 0.22f,
        (Color){255, 100, 25, 100},
        (Color){255, 40, 20, 0});
}

// --------------------------------------------------
// BATTLEFIELD FLEET
// --------------------------------------------------

static void DrawGalaxyShip(float x, float y,
                           float scale, float phase,
                           Color hullColor,
                           Color engineColor)
{
    float time = (float)GetTime();

    y += sinf(time * 0.35f + phase) * 3.0f;

    // Engine glow
    DrawCircleGradient(
        (Vector2){(int)(x - scale), (int)y},
        scale * 1.8f,
        ColorAlpha(engineColor, 0.42f),
        ColorAlpha(engineColor, 0.0f));

    // Main hull
    DrawTriangle(
        (Vector2){x + scale * 1.7f, y},
        (Vector2){x - scale, y - scale * 0.35f},
        (Vector2){x - scale, y + scale * 0.35f},
        hullColor);

    // Wings
    DrawTriangle(
        (Vector2){x + scale * 0.2f, y},
        (Vector2){x - scale * 0.7f, y - scale * 0.8f},
        (Vector2){x - scale * 0.5f, y - scale * 0.1f},
        hullColor);

    DrawTriangle(
        (Vector2){x + scale * 0.2f, y},
        (Vector2){x - scale * 0.7f, y + scale * 0.8f},
        (Vector2){x - scale * 0.5f, y + scale * 0.1f},
        hullColor);

    // Cockpit
    DrawCircleV(
        (Vector2){x + scale * 0.55f, y},
        scale * 0.14f,
        engineColor);

    // Engine trail
    DrawLineEx(
        (Vector2){x - scale * 0.9f, y},
        (Vector2){x - scale * 2.0f, y},
        1.5f,
        ColorAlpha(engineColor, 0.7f));
}

static void DrawBattleFleet(int width, int height)
{
    Color hull = {90, 105, 125, 185};

    DrawGalaxyShip(
        width * 0.39f, height * 0.30f,
        height * 0.014f, 0.0f,
        hull, (Color){255, 185, 55, 220});

    DrawGalaxyShip(
        width * 0.58f, height * 0.17f,
        height * 0.018f, 1.0f,
        hull, (Color){255, 105, 35, 220});

    DrawGalaxyShip(
        width * 0.68f, height * 0.39f,
        height * 0.012f, 2.0f,
        hull, (Color){255, 195, 70, 220});

    DrawGalaxyShip(
        width * 0.30f, height * 0.80f,
        height * 0.013f, 3.0f,
        hull, (Color){255, 155, 40, 220});

    DrawGalaxyShip(
        width * 0.76f, height * 0.76f,
        height * 0.018f, 4.0f,
        (Color){110, 65, 75, 200},
        (Color){255, 50, 60, 220});
}

// --------------------------------------------------
// APOCALYPTIC DEBRIS
// --------------------------------------------------

static void DrawApocalypticDebris(int width, int height)
{
    float time = (float)GetTime();

    for (int i = 0; i < 30; i++)
    {
        float x = width * 0.72f +
                  (float)((i * 173 + 91) % (int)(width * 0.28f));

        float y = (float)((i * 83 + 47) % height);

        x += sinf(time * 0.12f + i) * 5.0f;
        y += cosf(time * 0.08f + i) * 4.0f;

        float size = 2.5f + (i % 5) * 2.0f;

        Color rock = (i % 3 == 0)
                         ? (Color){105, 45, 60, 190}
                         : (Color){45, 20, 35, 210};

        DrawPoly(
            (Vector2){x, y},
            6, size,
            i * 17.0f + time * 2.0f,
            rock);

        DrawPolyLines(
            (Vector2){x, y},
            6, size,
            i * 17.0f + time * 2.0f,
            (Color){210, 65, 70, 90});
    }
}

// --------------------------------------------------
// ENERGY STREAKS
// --------------------------------------------------

static void DrawGalacticEnergyTrails(int width, int height)
{
    float time = (float)GetTime();

    for (int i = 0; i < 15; i++)
    {
        float progress = fmodf(
            time * (0.035f + i * 0.004f) + i * 0.17f,
            1.0f);

        float x = progress * width;

        float y = height * (0.12f + (i % 7) * 0.12f);

        float length = width * 0.025f;

        Color color;

        if (x < width * 0.33f)
            color = (Color){65, 255, 135, 90};
        else if (x < width * 0.67f)
            color = (Color){255, 185, 45, 100};
        else
            color = (Color){255, 55, 65, 100};

        DrawLineEx(
            (Vector2){x, y},
            (Vector2){x - length, y + height * 0.008f},
            1.3f,
            color);

        DrawCircleV(
            (Vector2){x, y},
            1.5f,
            color);
    }

    // Battle laser exchange
    DrawLineEx(
        (Vector2){width * 0.38f, height * 0.43f},
        (Vector2){width * 0.57f, height * 0.38f},
        1.4f,
        (Color){255, 180, 45, 100});

    DrawLineEx(
        (Vector2){width * 0.56f, height * 0.48f},
        (Vector2){width * 0.73f, height * 0.53f},
        1.4f,
        (Color){255, 70, 55, 100});
}

// --------------------------------------------------
// TERRITORY BOUNDARIES
// --------------------------------------------------

static void DrawTerritoryBoundaries(int width, int height)
{
    float time = (float)GetTime();

    float pulse = 0.65f + 0.20f * sinf(time * 1.2f);

    int positions[2] = {
        (int)(width * 0.335f),
        (int)(width * 0.665f)};

    Color boundaryColors[2] = {
        (Color){120, 220, 150, 255},
        (Color){255, 125, 100, 255}};

    for (int i = 0; i < 2; i++)
    {
        Color color = boundaryColors[i];

        // Soft outer glow
        DrawRectangle(
            positions[i] - 8, 0,
            16, height,
            ColorAlpha(color, 0.025f));

        DrawRectangle(
            positions[i] - 4, 0,
            8, height,
            ColorAlpha(color, 0.06f));

        // Main luminous line
        DrawRectangle(
            positions[i] - 1, 0,
            2, height,
            ColorAlpha(color, pulse));

        // Moving luminous accents
        for (int j = 0; j < 5; j++)
        {
            float y = fmodf(
                time * 65.0f + j * (height / 5.0f),
                (float)height);

            DrawCircle(
                positions[i],
                (int)y,
                3.0f,
                ColorAlpha(COLOR_PURE_WHITE, 0.75f));
        }
    }
}

// --------------------------------------------------
// COMPLETE GALAXY BACKGROUND
// --------------------------------------------------

static void DrawIntergalacticWarBackground(void)
{
    int width = GetScreenWidth();
    int height = GetScreenHeight();

    DrawGalaxyAtmosphere(width, height);
    DrawGalacticNebulae(width, height);
    DrawGalaxyStars(width, height);

    // Three distinct territories
    DrawTrainingPlanet(width, height);
    DrawBattlefieldSun(width, height);
    DrawApocalypsePlanet(width, height);

    // Battlefield elements
    DrawBattleFleet(width, height);
    DrawApocalypticDebris(width, height);

    // Animated effects
    DrawGalacticEnergyTrails(width, height);

    // Restore the two luminous territory boundaries
    DrawTerritoryBoundaries(width, height);
}

// ==================================================
// ANIMATED ENERGY ORB
// ==================================================

static void DrawEnergyOrb(Vector2 center, Color color, float phase)
{
    float time = (float)GetTime();

    float radius = 7.0f + sinf(time * 3.0f + phase) * 2.0f;
    float offset = sinf(time * 1.4f + phase) * 9.0f;

    Vector2 position = {
        center.x + offset,
        center.y};

    DrawCircleV(position, radius + 13,
                ColorAlpha(color, 22.0f / 255.0f));

    DrawCircleV(position, radius + 7,
                ColorAlpha(color, 55.0f / 255.0f));

    DrawCircleV(position, radius,
                COLOR_PURE_WHITE);

    DrawCircleV(position, radius * 0.55f,
                color);
}

// ==================================================
// CARD IMAGE
// ==================================================

static void DrawLevelCardImage(const Texture2D *texture,
                               Rectangle imageBounds,
                               Color accentColor)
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
            COLOR_PURE_WHITE);
    }

    DrawRectangleGradientV(
        (int)imageBounds.x,
        (int)(imageBounds.y + imageBounds.height * 0.55f),
        (int)imageBounds.width,
        (int)(imageBounds.height * 0.45f),
        ColorAlpha(COLOR_INTERFACE_PANEL_DARK, 0.0f),
        ColorAlpha(COLOR_INTERFACE_PANEL_DARK, 230.0f / 255.0f));

    float scan = fmodf((float)GetTime() * 75.0f,
                       imageBounds.height);

    DrawRectangle(
        (int)imageBounds.x,
        (int)(imageBounds.y + scan),
        (int)imageBounds.width,
        2,
        ColorAlpha(accentColor, 35.0f / 255.0f));
}

// ==================================================
// DIFFICULTY CARD
// ==================================================

static void DrawLevelCard(Rectangle bounds,
                          const Texture2D *texture,
                          const char *number,
                          const char *title,
                          const char *description,
                          const char *detail,
                          Color accentColor,
                          bool selected,
                          float phase)
{
    float time = (float)GetTime();

    float glow = selected
                     ? 1.0f
                     : 0.75f + 0.25f * sinf(time * 2.0f + phase);

    float imageHeight = bounds.height * (selected ? 0.56f : 0.68f);

    Rectangle imageBounds = {
        bounds.x + 3,
        bounds.y + 3,
        bounds.width - 6,
        imageHeight};

    // Outer glow
    DrawRectangleRounded(
        (Rectangle){
            bounds.x - (selected ? 7 : 4),
            bounds.y - (selected ? 7 : 4),
            bounds.width + (selected ? 14 : 8),
            bounds.height + (selected ? 14 : 8)},
        0.045f, 12,
        ColorAlpha(accentColor, (selected ? 40.0f : 15.0f) / 255.0f));

    // Card body
    DrawRectangleRounded(
        bounds, 0.045f, 12,
        COLOR_INTERFACE_PANEL_DARK);

    // Illustration
    DrawLevelCardImage(texture, imageBounds, accentColor);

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
        2,
        ColorAlpha(accentColor, 150.0f / 255.0f));

    // Number badge
    Rectangle numberBox = {
        bounds.x + 20,
        bounds.y + 18,
        selected ? 76.0f : 62.0f,
        selected ? 54.0f : 45.0f};

    DrawRectangleRounded(
        numberBox, 0.2f, 8,
        ColorAlpha(accentColor, 35.0f / 255.0f));

    DrawRectangleLinesEx(
        numberBox, 2,
        ColorAlpha(accentColor, 230.0f / 255.0f));

    float numberSize = selected ? 27.0f : 22.0f;

    Vector2 measuredNumber = MeasureTextEx(
        GetFontDefault(), number, numberSize, 2);

    DrawTextEx(
        GetFontDefault(), number,
        (Vector2){
            numberBox.x + (numberBox.width - measuredNumber.x) / 2,
            numberBox.y + (numberBox.height - numberSize) / 2},
        numberSize, 2, COLOR_PURE_WHITE);

    // Energy orb
    DrawEnergyOrb(
        (Vector2){
            bounds.x + bounds.width * 0.82f,
            bounds.y + imageHeight * 0.30f},
        accentColor, phase);

    // Title
    DrawTextGlow(
        title,
        (Vector2){
            bounds.x + 24,
            bounds.y + imageHeight + (selected ? 23 : 19)},
        selected ? 29 : 22,
        1, accentColor);

    if (selected)
    {
        DrawTextEx(
            GetFontDefault(), description,
            (Vector2){
                bounds.x + 24,
                bounds.y + imageHeight + 70},
            18, 1, COLOR_STARLIGHT);

        DrawTextEx(
            GetFontDefault(), detail,
            (Vector2){
                bounds.x + 24,
                bounds.y + imageHeight + 105},
            15, 1,
            ColorAlpha(COLOR_STARLIGHT, 170.0f / 255.0f));

        const char *deployText = "[ ENTER ] DEPLOY";

        float deployFontSize = 16.0f;
        float deploySpacing = 1.0f;
        float horizontalPadding = 16.0f;

        Vector2 deployTextSize = MeasureTextEx(
            GetFontDefault(),
            deployText,
            deployFontSize,
            deploySpacing);

        float buttonWidth = deployTextSize.x + horizontalPadding * 2;
        float buttonHeight = 38.0f;

        Rectangle deployButton = {
            bounds.x + 24,
            bounds.y + bounds.height - 58,
            buttonWidth,
            buttonHeight};

        DrawRectangleRounded(
            deployButton,
            0.2f, 8,
            ColorAlpha(accentColor, 35.0f / 255.0f));

        DrawRectangleLinesEx(
            deployButton,
            2, accentColor);

        DrawTextEx(
            GetFontDefault(),
            deployText,
            (Vector2){
                deployButton.x + (deployButton.width - deployTextSize.x) / 2.0f,
                deployButton.y + (deployButton.height - deployFontSize) / 2.0f},
            deployFontSize,
            deploySpacing,
            COLOR_PURE_WHITE);
    }
    else
    {
        DrawTextEx(
            GetFontDefault(), "SELECT THIS LEVEL",
            (Vector2){
                bounds.x + 24,
                bounds.y + imageHeight + 58},
            15, 1,
            ColorAlpha(COLOR_STARLIGHT, 170.0f / 255.0f));
    }

    // Neon border
    DrawRectangleLinesEx(
        bounds, selected ? 4 : 2,
        ColorAlpha(accentColor, (selected ? 230.0f : 120.0f) / 255.0f));

    // Corner accents
    DrawRectangle(
        (int)bounds.x + 16,
        (int)bounds.y + 8,
        selected ? 55 : 42,
        3,
        ColorAlpha(accentColor, glow));

    DrawRectangle(
        (int)(bounds.x + bounds.width - (selected ? 71 : 58)),
        (int)(bounds.y + bounds.height - 11),
        selected ? 55 : 42,
        3,
        ColorAlpha(accentColor, glow));
}

// ==================================================
// BACK BUTTON
// ==================================================

static void DrawLevelBackButton(void)
{
    float x = 38;
    float y = (float)GetScreenHeight() - 105;

    Rectangle panel = {x, y, 390, 68};

    DrawRectangleRounded(
        panel,
        0.16f,
        10,
        COLOR_INTERFACE_BACK_PANEL);

    DrawRectangleLinesEx(
        panel,
        2,
        ColorAlpha(COLOR_INTERFACE_CYAN, 190.0f / 255.0f));

    Rectangle keyBox = {
        x + 12,
        y + 9,
        50,
        50};

    DrawRectangleRounded(
        keyBox,
        0.15f,
        8,
        COLOR_INTERFACE_BACK_KEY);

    DrawRectangleLinesEx(
        keyBox,
        2,
        COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(),
        "B",
        (Vector2){x + 27, y + 16},
        31,
        1,
        COLOR_PURE_WHITE);

    DrawTextEx(
        GetFontDefault(),
        "BACK TO MODE SELECT",
        (Vector2){x + 78, y + 12},
        19,
        1,
        COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(),
        "Return to difficulty selection",
        (Vector2){x + 78, y + 38},
        13,
        1,
        COLOR_STARLIGHT);

    DrawTextEx(
        GetFontDefault(),
        "<",
        (Vector2){x + 350, y + 17},
        30,
        1,
        COLOR_INTERFACE_CYAN);
}

// ==================================================
// LEVEL SELECTION SCREEN
// ==================================================

void DrawLevelSelectionScreen(
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *easyTexture,
    const Texture2D *mediumTexture,
    const Texture2D *hardTexture)
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    (void)bgTexture;

    // Determine selected difficulty
    int selectedIndex = 0;

    if (currentScreen == NIVEAUM)
        selectedIndex = 1;
    else if (currentScreen == NIVEAUD)
        selectedIndex = 2;

    // Persistent animated scales
    static float cardScales[3] = {
        1.08f, 0.86f, 0.86f};

    // Smooth scale transition
    for (int i = 0; i < 3; i++)
    {
        float targetScale = (i == selectedIndex) ? 1.08f : 0.86f;

        float speed = GetFrameTime() * 6.0f;

        if (speed > 1.0f)
            speed = 1.0f;

        cardScales[i] +=
            (targetScale - cardScales[i]) * speed;
    }

    // Three-color galaxy background
    ClearBackground(COLOR_DEEP_SPACE);
    DrawIntergalacticWarBackground();

    // Readability overlay
    DrawRectangle(
        0, 0, screenWidth, screenHeight,
        ColorAlpha(COLOR_INTERFACE_OVERLAY, 75.0f / 255.0f));

    // Top HUD
    DrawTextEx(
        GetFontDefault(), "GALACTIC PONG",
        (Vector2){35, 25},
        20, 2, COLOR_INTERFACE_CYAN);

    DrawTextEx(
        GetFontDefault(), "DIFFICULTY CONFIGURATION",
        (Vector2){screenWidth - 340, 25},
        18, 2, COLOR_COSMIC_PURPLE);

    // Main title
    DrawCenteredText(
        "SELECT DIFFICULTY LEVEL",
        screenHeight * 0.105f,
        55, 3, COLOR_PURE_WHITE);

    DrawCenteredText(
        "CHOOSE YOUR CHALLENGE",
        screenHeight * 0.19f,
        19, 2, COLOR_INTERFACE_CYAN);

    // Card dimensions
    float baseWidth = screenWidth * 0.28f;
    float baseHeight = screenHeight * 0.50f;

    float centerY = screenHeight * 0.58f;

    float cardCenters[3] = {
        screenWidth * 0.18f,
        screenWidth * 0.50f,
        screenWidth * 0.82f};

    const Texture2D *textures[3] = {
        easyTexture,
        mediumTexture,
        hardTexture};

    const char *numbers[3] = {
        "01", "02", "03"};

    const char *titles[3] = {
        "TRAINING MODE",
        "COMBAT MODE",
        "ELITE MODE"};

    const char *descriptions[3] = {
        "LEARN THE BASICS.",
        "A BALANCED CHALLENGE.",
        "ONLY FOR ELITE PILOTS."};

    const char *details[3] = {
        "Practice and improve your skills.",
        "Test your abilities against the AI.",
        "Face the ultimate challenge."};

    Color accents[3] = {
        COLOR_LEVEL_EASY,
        COLOR_LEVEL_MEDIUM,
        COLOR_LEVEL_HARD};

    // Draw the three difficulty cards
    for (int i = 0; i < 3; i++)
    {
        float width = baseWidth * cardScales[i];
        float height = baseHeight * cardScales[i];

        Rectangle bounds = {
            cardCenters[i] - width / 2.0f,
            centerY - height / 2.0f,
            width,
            height};

        DrawLevelCard(
            bounds,
            textures[i],
            numbers[i],
            titles[i],
            descriptions[i],
            details[i],
            accents[i],
            i == selectedIndex,
            (float)i * 2.0f);
    }

    // Back button
    DrawLevelBackButton();

    // Bottom controls
    DrawTextEx(
        GetFontDefault(),
        "< LEFT     |     ENTER SELECT     |     RIGHT >",
        (Vector2){
            screenWidth - 510,
            screenHeight - 75},
        17, 2, COLOR_STARLIGHT);

    DrawTextEx(
        GetFontDefault(),
        "GALACTIC PONG  //  DIFFICULTY SELECTOR",
        (Vector2){
            screenWidth - 510,
            screenHeight - 42},
        13, 1,
        ColorAlpha(COLOR_STARLIGHT, 150.0f / 255.0f));
}
