#include "raylib.h"
#include "model.h"
#include "controller.h"
#include "view.h"

typedef struct
{
    Texture2D bg;
    Texture2D g;
    Texture2D h;
    Texture2D n;
    Texture2D m;
} Textures;

void LoadResources(Textures *textures, Music *music)
{
    // Chargement de la musique
    if (FileExists("assets/music/pong.mp3"))
    {
        *music = LoadMusicStream("assets/music/pong.mp3");
        PlayMusicStream(*music);
    }
    else
    {
        TraceLog(LOG_WARNING, "Music file not found: assets/music/pong.mp3");
    }

    // Image de fond principale
    textures->bg = LoadTexture("assets/image/pong.png");

    // Images des différents modes
    textures->g = LoadTexture("assets/image/galaxie.png");
    textures->h = LoadTexture("assets/image/galaxie.png");
    textures->n = LoadTexture("assets/image/galaxie.png");

    // Image de fin de partie
    textures->m = LoadTexture("assets/image/try.png");
}

void UnloadResources(Textures *textures, Music *music)
{
    UnloadMusicStream(*music);
    UnloadTexture(textures->bg);
    UnloadTexture(textures->g);
    UnloadTexture(textures->h);
    UnloadTexture(textures->n);
    UnloadTexture(textures->m);
}

int main()
{
    // Initialisation
    GameState state;
    InitWindow(0, 0, "Star Pong: Galactic War"); // Taille par d�faut
    InitAudioDevice();
    SetWindowPosition(0, 0);
    SetWindowSize(GetScreenWidth(), GetScreenHeight()); // ou ce que tu veux comme taille
    SetTargetFPS(60);
    InitializeElements(&state);

    // Chargement des ressources
    Textures textures;
    Music music;
    LoadResources(&textures, &music);

    GameScreen currentScreen = TITLE;
    bool pause = false;

    // Boucle principale
    while (!WindowShouldClose())
    {
        UpdateMusicStream(music);
        HandleInput(&state, &currentScreen, &pause, music);
        HandleGameLogic(&state, currentScreen);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        switch (currentScreen)
        {
        case TITLE:
            DrawTitleScreen(&textures.bg);
            break;
        case HOW:
            DrawHowToPlayScreen(&textures.bg);
            break;
        case MODE:
            DrawModeSelectionScreen(&textures.bg);
            break;
        case NIVEAUF:
        case NIVEAUM:
        case NIVEAUD:
            DrawLevelSelectionScreen(currentScreen, &textures.bg);
            break;
        case GAMEPLAYMUL:
        case GAMEPLAYF:
        case GAMEPLAYM:
        case GAMEPLAYD:
            DrawGameScreen(&state, currentScreen, &textures.bg, &textures.h, &textures.n, &textures.g);
            break;
        case PAUSEF:
        case PAUSEM:
        case PAUSED:
        case PAUSEMUL:
            DrawPauseScreen(currentScreen, &textures.bg, &textures.h, &textures.n, &textures.g);
            break;
        case ENDINGV:
        case ENDINGL:
            DrawEndScreen(currentScreen, &textures.m);
            break;
        case ENDWIN:
        case ENDLOSE:
            break;
        }

        EndDrawing();
    }

    // Nettoyage
    UnloadResources(&textures, &music);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
