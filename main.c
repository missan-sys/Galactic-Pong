#include "raylib.h"
#include "model.h"
#include "controller.h"

#include "interfaces/title/title.h"
#include "interfaces/how_to_play/how_to_play.h"
#include "interfaces/mode_selection/mode_selection.h"
#include "interfaces/level_selection/level_selection.h"
#include "interfaces/gameplay/gameplay.h"
#include "interfaces/pause/pause.h"
#include "interfaces/end_screen/end_screen.h"

#include <stdbool.h>

// ==================================================
// RESOURCES
// ==================================================

typedef struct
{
    Texture2D soloMode;
    Texture2D multiplayerMode;

    Texture2D easyLevel;
    Texture2D mediumLevel;
    Texture2D hardLevel;

    Music music;
    bool musicLoaded;

} GameResources;

// ==================================================
// RESOURCE MANAGEMENT
// ==================================================

static void LoadResources(GameResources *resources)
{
    // Music
    if (FileExists("assets/music/pong.mp3"))
    {
        resources->music = LoadMusicStream("assets/music/pong.mp3");
        resources->musicLoaded = true;

        PlayMusicStream(resources->music);
    }
    else
    {
        resources->musicLoaded = false;

        TraceLog(LOG_WARNING,
                 "Music file not found: assets/music/pong.mp3");
    }

    // Mode selection illustrations
    resources->soloMode =
        LoadTexture("assets/image/modes/solo_mission.png");

    resources->multiplayerMode =
        LoadTexture("assets/image/modes/multiplayer_combat.png");

    // Level selection illustrations
    resources->easyLevel =
        LoadTexture("assets/image/levels/easy_training.png");

    resources->mediumLevel =
        LoadTexture("assets/image/levels/medium_combat.png");

    resources->hardLevel =
        LoadTexture("assets/image/levels/hard_elite.png");
}

static void UnloadResources(GameResources *resources)
{
    // Music
    if (resources->musicLoaded)
    {
        UnloadMusicStream(resources->music);
    }

    // Mode selection illustrations
    UnloadTexture(resources->soloMode);
    UnloadTexture(resources->multiplayerMode);

    // Level selection illustrations
    UnloadTexture(resources->easyLevel);
    UnloadTexture(resources->mediumLevel);
    UnloadTexture(resources->hardLevel);
}

// ==================================================
// GAME INITIALIZATION
// ==================================================

static void InitializeGame(GameState *state)
{
    SetConfigFlags(FLAG_FULLSCREEN_MODE);

    InitWindow(0, 0, "Galactic Pong");
    InitAudioDevice();

    SetTargetFPS(60);

    InitializeElements(state);
}

// ==================================================
// SCREEN DRAWING
// ==================================================

static void DrawCurrentScreen(
    GameState *state,
    GameScreen currentScreen,
    GameResources *resources,
    int selectedMode)
{
    switch (currentScreen)
    {
    case TITLE:
        DrawTitleScreen(NULL);
        break;

    case HOW:
        DrawHowToPlayScreen(NULL);
        break;

    case MODE:
        DrawModeSelectionScreen(
            NULL,
            &resources->soloMode,
            &resources->multiplayerMode,
            selectedMode);
        break;

    case NIVEAUF:
    case NIVEAUM:
    case NIVEAUD:
        DrawLevelSelectionScreen(
            currentScreen,
            NULL,
            &resources->easyLevel,
            &resources->mediumLevel,
            &resources->hardLevel);
        break;

    case GAMEPLAYMUL:
    case GAMEPLAYF:
    case GAMEPLAYM:
    case GAMEPLAYD:
        DrawGameScreen(
            state,
            currentScreen,
            NULL,
            NULL,
            NULL,
            NULL);
        break;

    case PAUSEF:
    case PAUSEM:
    case PAUSED:
    case PAUSEMUL:
        DrawPauseScreen(
            currentScreen,
            NULL,
            NULL,
            NULL,
            NULL);
        break;

    case ENDINGV:
    case ENDINGL:
        DrawEndScreen(currentScreen);
        break;

    case ENDWIN:
    case ENDLOSE:
        break;
    }
}

// ==================================================
// MAIN
// ==================================================

int main(void)
{
    // Initialization
    GameState state = {0};
    InitializeGame(&state);

    // Resources
    GameResources resources = {0};
    LoadResources(&resources);

    // Game state
    GameScreen currentScreen = TITLE;
    bool pause = false;
    int selectedMode = 0;

    // Main loop
    while (!WindowShouldClose())
    {
        if (resources.musicLoaded)
        {
            UpdateMusicStream(resources.music);
        }

        HandleInput(
            &state,
            &currentScreen,
            &pause,
            resources.music,
            &selectedMode);

        HandleGameLogic(&state, currentScreen);

        BeginDrawing();

        ClearBackground(RAYWHITE);

        DrawCurrentScreen(
            &state,
            currentScreen,
            &resources,
            selectedMode);

        EndDrawing();
    }

    // Cleanup
    UnloadResources(&resources);

    CloseAudioDevice();
    CloseWindow();

    return 0;
}
