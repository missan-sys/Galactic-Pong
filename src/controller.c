
#include "controller.h"
#include "pause.h"

#include <stdlib.h>

// ==================================================
// PAUSE MENU STATE
// ==================================================

static int selectedPauseOption = 0;

enum PauseOption
{
    PAUSE_RESUME = 0,
    PAUSE_RESTART,
    PAUSE_MAIN_MENU,
    PAUSE_OPTION_COUNT
};

// ==================================================
// SCREEN HELPERS
// ==================================================

static GameScreen GetGameplayScreen(GameScreen pauseScreen)
{
    switch (pauseScreen)
    {
    case PAUSEF:
        return GAMEPLAYF;

    case PAUSEM:
        return GAMEPLAYM;

    case PAUSED:
        return GAMEPLAYD;

    case PAUSEMUL:
        return GAMEPLAYMUL;

    default:
        return TITLE;
    }
}

static GameScreen GetPauseScreen(GameScreen gameplayScreen)
{
    switch (gameplayScreen)
    {
    case GAMEPLAYF:
        return PAUSEF;

    case GAMEPLAYM:
        return PAUSEM;

    case GAMEPLAYD:
        return PAUSED;

    case GAMEPLAYMUL:
        return PAUSEMUL;

    default:
        return gameplayScreen;
    }
}

// ==================================================
// PAUSE HELPERS
// ==================================================

static void OpenPause(
    GameScreen *currentScreen,
    bool *pause,
    Music music)
{
    *currentScreen = GetPauseScreen(*currentScreen);
    *pause = true;

    selectedPauseOption = PAUSE_RESUME;
    SetPauseSelection(selectedPauseOption);

    PauseMusicStream(music);
}

static void ClosePause(
    GameScreen *currentScreen,
    bool *pause,
    Music music)
{
    *currentScreen = GetGameplayScreen(*currentScreen);
    *pause = false;

    ResumeMusicStream(music);
}

// ==================================================
// GAME RESET
// ==================================================

static void ResetGame(GameState *state)
{
    InitializeElements(state);
}

// ==================================================
// GAME LOGIC
// ==================================================

void HandleGameLogic(GameState *state, GameScreen currentScreen)
{
    switch (currentScreen)
    {
    case GAMEPLAYF:
        state->vitesse = 1.5f;
        break;

    case GAMEPLAYM:
        state->vitesse = 1.6f;
        break;

    case GAMEPLAYD:
        state->vitesse = 1.7f;
        break;

    case GAMEPLAYMUL:
        state->vitesse = 1.5f;
        break;

    default:
        return;
    }

    MoveBall(state);
    BallAndRacket(state);
    CollisionWithBorders(state);
    UpdateScore(state);
}

// ==================================================
// PAUSE INPUT
// ==================================================

static void HandlePauseInput(
    GameState *state,
    GameScreen *currentScreen,
    bool *pause,
    Music music)
{
    // Navigate upward
    if (IsKeyPressed(KEY_UP))
    {
        selectedPauseOption--;

        if (selectedPauseOption < 0)
            selectedPauseOption = PAUSE_OPTION_COUNT - 1;
    }

    // Navigate downward
    if (IsKeyPressed(KEY_DOWN))
    {
        selectedPauseOption++;

        if (selectedPauseOption >= PAUSE_OPTION_COUNT)
            selectedPauseOption = 0;
    }

    // Update visual selection
    SetPauseSelection(selectedPauseOption);

    // Validate selection
    if (IsKeyPressed(KEY_ENTER))
    {
        switch (selectedPauseOption)
        {
            // ------------------------------------------
            // RESUME
            // ------------------------------------------

        case PAUSE_RESUME:

            ClosePause(currentScreen, pause, music);

            break;

            // ------------------------------------------
            // RESTART
            // ------------------------------------------

        case PAUSE_RESTART:

            ResetGame(state);

            *currentScreen = GetGameplayScreen(*currentScreen);
            *pause = false;

            ResumeMusicStream(music);

            selectedPauseOption = PAUSE_RESUME;
            SetPauseSelection(selectedPauseOption);

            break;

            // ------------------------------------------
            // MAIN MENU
            // ------------------------------------------

        case PAUSE_MAIN_MENU:

            ResetGame(state);

            *currentScreen = MODE;
            *pause = false;

            ResumeMusicStream(music);

            selectedPauseOption = PAUSE_RESUME;
            SetPauseSelection(selectedPauseOption);

            break;

        default:
            break;
        }
    }

    // ESC resumes the game directly
    if (IsKeyPressed(KEY_ESCAPE))
    {
        ClosePause(currentScreen, pause, music);
    }
}

// ==================================================
// END SCREEN INPUT
// ==================================================

static void HandleEndScreenInput(
    GameState *state,
    GameScreen *currentScreen,
    int *selectedMode)
{
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE))
    {
        // Reset all game elements before leaving
        // the victory or defeat screen.
        ResetGame(state);

        // Multiplayer returns to mode selection.
        // Solo returns to level selection.
        if (selectedMode != NULL && *selectedMode == 1)
        {
            *currentScreen = MODE;
        }
        else
        {
            *currentScreen = NIVEAUF;
        }
    }
}

// ==================================================
// MAIN INPUT
// ==================================================

void HandleInput(
    GameState *state,
    GameScreen *currentScreen,
    bool *pause,
    Music music,
    int *selectedMode)
{
    // ==================================================
    // PAUSE SCREENS
    // ==================================================

    switch (*currentScreen)
    {
    case PAUSEF:
    case PAUSEM:
    case PAUSED:
    case PAUSEMUL:

        HandlePauseInput(
            state,
            currentScreen,
            pause,
            music);

        return;

    default:
        break;
    }

    // ==================================================
    // END SCREENS
    // ==================================================

    switch (*currentScreen)
    {
    case ENDWIN:
    case ENDLOSE:
    case ENDINGV:
    case ENDINGL:

        HandleEndScreenInput(
            state,
            currentScreen,
            selectedMode);

        return;

    default:
        break;
    }

    // ==================================================
    // TITLE
    // ==================================================

    switch (*currentScreen)
    {
    case TITLE:

        if (IsKeyPressed(KEY_ENTER) ||
            IsGestureDetected(GESTURE_TAP))
        {
            *currentScreen = MODE;
        }
        else if (IsKeyPressed(KEY_H))
        {
            *currentScreen = HOW;
        }
        else if (IsKeyPressed(KEY_ESCAPE))
        {
            CloseWindow();
        }

        break;

        // ==================================================
        // HOW TO PLAY
        // ==================================================

    case HOW:

        if (IsKeyPressed(KEY_B) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = TITLE;
        }

        break;

        // ==================================================
        // MODE SELECTION
        // ==================================================

    case MODE:

        if (selectedMode != NULL)
        {
            if (IsKeyPressed(KEY_LEFT))
            {
                *selectedMode = 0;
            }
            else if (IsKeyPressed(KEY_RIGHT))
            {
                *selectedMode = 1;
            }

            if (IsKeyPressed(KEY_ENTER))
            {
                if (*selectedMode == 0)
                {
                    *currentScreen = NIVEAUF;
                }
                else
                {
                    ResetGame(state);
                    *currentScreen = GAMEPLAYMUL;
                }
            }
        }

        if (IsKeyPressed(KEY_B) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = TITLE;
        }

        break;

        // ==================================================
        // LEVEL SELECTION - EASY
        // ==================================================

    case NIVEAUF:

        if (IsKeyPressed(KEY_ENTER))
        {
            ResetGame(state);
            *currentScreen = GAMEPLAYF;
        }

        if (IsKeyPressed(KEY_RIGHT))
        {
            *currentScreen = NIVEAUM;
        }

        if (IsKeyPressed(KEY_B) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = MODE;
        }

        break;

        // ==================================================
        // LEVEL SELECTION - MEDIUM
        // ==================================================

    case NIVEAUM:

        if (IsKeyPressed(KEY_ENTER))
        {
            ResetGame(state);
            *currentScreen = GAMEPLAYM;
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            *currentScreen = NIVEAUF;
        }

        if (IsKeyPressed(KEY_RIGHT))
        {
            *currentScreen = NIVEAUD;
        }

        if (IsKeyPressed(KEY_B) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = MODE;
        }

        break;

        // ==================================================
        // LEVEL SELECTION - HARD
        // ==================================================

    case NIVEAUD:

        if (IsKeyPressed(KEY_ENTER))
        {
            ResetGame(state);
            *currentScreen = GAMEPLAYD;
        }

        if (IsKeyPressed(KEY_LEFT))
        {
            *currentScreen = NIVEAUM;
        }

        if (IsKeyPressed(KEY_B) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = MODE;
        }

        break;

        // ==================================================
        // MULTIPLAYER
        // ==================================================

    case GAMEPLAYMUL:

        if (IsKeyPressed(KEY_G) ||
            IsKeyPressed(KEY_P) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            OpenPause(currentScreen, pause, music);
            break;
        }

        // Left racket
        if (IsKeyDown(KEY_A))
        {
            MoveRacket(&state->leftRacket, DOWN, state);
        }
        else if (IsKeyDown(KEY_Q))
        {
            MoveRacket(&state->leftRacket, UP, state);
        }

        // Right racket
        if (IsKeyDown(KEY_UP))
        {
            MoveRacket(&state->rightRacket, UP, state);
        }
        else if (IsKeyDown(KEY_DOWN))
        {
            MoveRacket(&state->rightRacket, DOWN, state);
        }

        // Check winner
        if (state->leftScore >= 11 &&
            abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 1;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 &&
                 abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 2;
            *currentScreen = ENDINGV;
        }

        break;

        // ==================================================
        // EASY GAMEPLAY
        // ==================================================

    case GAMEPLAYF:

        if (IsKeyPressed(KEY_G) ||
            IsKeyPressed(KEY_P) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            OpenPause(currentScreen, pause, music);
            break;
        }

        // AI left racket
        if (state->ball.y > state->leftRacket.y &&
            state->ball.x < GetScreenHeight() / 3)
        {
            MoveRacket(&state->leftRacket, DOWN, state);
        }
        else if (state->ball.y < state->leftRacket.y &&
                 state->ball.x < GetScreenHeight() / 3)
        {
            MoveRacket(&state->leftRacket, UP, state);
        }

        // Player right racket
        if (IsKeyDown(KEY_UP))
        {
            MoveRacket(&state->rightRacket, UP, state);
        }
        else if (IsKeyDown(KEY_DOWN))
        {
            MoveRacket(&state->rightRacket, DOWN, state);
        }

        // Check winner
        if (state->leftScore >= 11 &&
            abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 1;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 &&
                 abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 2;
            *currentScreen = ENDINGV;
        }

        break;

        // ==================================================
        // MEDIUM GAMEPLAY
        // ==================================================

    case GAMEPLAYM:

        if (IsKeyPressed(KEY_G) ||
            IsKeyPressed(KEY_P) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            OpenPause(currentScreen, pause, music);
            break;
        }

        // Teleport zones
        if ((state->ball.x >= 1150 &&
             state->ball.x <= 1200) &&
            ((state->ball.y >= 850 &&
              state->ball.y <= 950) ||
             (state->ball.y >= 50 &&
              state->ball.y <= 150)))
        {
            state->ball.y =
                (state->ball.y < 200) ? 800 : 200;
        }

        // Obstacle collision
        if (CheckCollisionCircleRec(
                state->ball,
                state->ballradius,
                state->OBC))
        {
            state->xx = -state->xx;
        }

        // AI left racket
        if (state->ball.y > state->leftRacket.y &&
            state->ball.x < GetScreenHeight() / 2)
        {
            MoveRacket(&state->leftRacket, DOWN, state);
        }
        else if (state->ball.y < state->leftRacket.y &&
                 state->ball.x < GetScreenHeight() / 2)
        {
            MoveRacket(&state->leftRacket, UP, state);
        }

        // Player right racket
        if (IsKeyDown(KEY_UP))
        {
            MoveRacket(&state->rightRacket, UP, state);
        }
        else if (IsKeyDown(KEY_DOWN))
        {
            MoveRacket(&state->rightRacket, DOWN, state);
        }

        // Move obstacle
        state->OBC.y += state->zz;

        if (state->OBC.y < state->top.y ||
            state->OBC.y > state->bottom.y)
        {
            state->zz = -state->zz;
        }

        // Check winner
        if (state->leftScore >= 11 &&
            abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 1;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 &&
                 abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 2;
            *currentScreen = ENDINGV;
        }

        break;

        // ==================================================
        // HARD GAMEPLAY
        // ==================================================

    case GAMEPLAYD:

        if (IsKeyPressed(KEY_G) ||
            IsKeyPressed(KEY_P) ||
            IsKeyPressed(KEY_ESCAPE))
        {
            OpenPause(currentScreen, pause, music);
            break;
        }

        // First obstacle collision
        if (CheckCollisionCircleRec(
                state->ball,
                state->ballradius,
                state->OBC))
        {
            state->xx = -state->xx;
        }

        // Second obstacle collision
        if (CheckCollisionCircleRec(
                state->ball,
                state->ballradius,
                state->OBCT))
        {
            state->xx = -state->xx;
        }

        // AI left racket
        if (state->ball.y > state->leftRacket.y &&
            state->ball.x < GetScreenHeight())
        {
            MoveRacket(&state->leftRacket, DOWN, state);
        }
        else if (state->ball.y < state->leftRacket.y &&
                 state->ball.x < GetScreenHeight())
        {
            MoveRacket(&state->leftRacket, UP, state);
        }

        // Move first obstacle
        state->OBC.y += state->zz;

        if (state->OBC.y < state->top.y ||
            state->OBC.y > state->bottom.y)
        {
            state->zz = -state->zz;
        }

        // Move second obstacle
        state->OBCT.y += state->hh;

        if (state->OBCT.y < state->top.y ||
            state->OBCT.y > state->bottom.y)
        {
            state->hh = -state->hh;
        }

        // Player right racket
        if (IsKeyDown(KEY_UP))
        {
            MoveRacket(&state->rightRacket, UP, state);
        }
        else if (IsKeyDown(KEY_DOWN))
        {
            MoveRacket(&state->rightRacket, DOWN, state);
        }

        // Check winner
        if (state->leftScore >= 11 &&
            abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 1;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 &&
                 abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = 2;
            *currentScreen = ENDINGV;
        }

        break;

    default:
        break;
    }
}
