#include "controller.h"

void HandleGameLogic(GameState *state, GameScreen currentScreen)
{
    switch (currentScreen)
    {
    case GAMEPLAYF:
        state->vitesse = 1.5;
        break;
    case GAMEPLAYM:
        state->vitesse = 1.6;
        break;
    case GAMEPLAYD:
        state->vitesse = 1.7;
        break;
    case GAMEPLAYMUL:
        state->vitesse = 1.5;
        break;
    default:
        return;
    }

    MoveBall(state);
    BallAndRacket(state);
    CollisionWithBorders(state);
    UpdateScore(state);
}

void HandleInput(GameState *state, GameScreen *currentScreen, bool *pause, Music music)
{
    if (IsKeyPressed(KEY_P))
    {
        *pause = !*pause;
        if (*pause)
            PauseMusicStream(music);
        else
            ResumeMusicStream(music);
    }

    switch (*currentScreen)
    {
    case TITLE:
        if (IsKeyPressed(KEY_ENTER) || IsGestureDetected(GESTURE_TAP))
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

    case HOW:
        if (IsKeyPressed(KEY_B) || IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = TITLE;
        }
        break;

    case MODE:
        if (IsKeyPressed(KEY_KP_1))
        {
            *currentScreen = NIVEAUF;
        }
        else if (IsKeyPressed(KEY_KP_2))
        {
            *currentScreen = GAMEPLAYMUL;
        }
        else if (IsKeyPressed(KEY_B) || IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = TITLE;
        }
        break;

    case NIVEAUF:
        if (IsKeyPressed(KEY_J))
            *currentScreen = GAMEPLAYF;
        if (IsKeyPressed(KEY_DOWN))
            *currentScreen = NIVEAUM;
        if (IsKeyPressed(KEY_B))
            *currentScreen = MODE;
        break;

    case NIVEAUM:
        if (IsKeyPressed(KEY_J))
            *currentScreen = GAMEPLAYM;
        if (IsKeyPressed(KEY_UP))
            *currentScreen = NIVEAUF;
        if (IsKeyPressed(KEY_DOWN))
            *currentScreen = NIVEAUD;
        if (IsKeyPressed(KEY_B))
            *currentScreen = MODE;
        break;

    case NIVEAUD:
        if (IsKeyPressed(KEY_J))
            *currentScreen = GAMEPLAYD;
        if (IsKeyPressed(KEY_UP))
            *currentScreen = NIVEAUM;
        if (IsKeyPressed(KEY_B))
            *currentScreen = MODE;
        break;

    case GAMEPLAYMUL:
        if (IsKeyPressed(KEY_G))
        {
            *currentScreen = PAUSEMUL;
        }

        if (IsKeyDown(KEY_A))
            MoveRacket(&state->leftRacket, DOWN, state);
        else if (IsKeyDown(KEY_Q))
            MoveRacket(&state->leftRacket, UP, state);

        if (IsKeyDown(KEY_UP))
            MoveRacket(&state->rightRacket, UP, state);
        else if (IsKeyDown(KEY_DOWN))
            MoveRacket(&state->rightRacket, DOWN, state);

        if (state->leftScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGV;
        }
        break;

    case GAMEPLAYF:
        if (IsKeyPressed(KEY_G))
        {
            *currentScreen = PAUSEF;
        }

        if (state->ball.y > state->leftRacket.y && state->ball.x < GetScreenHeight() / 3)
            MoveRacket(&state->leftRacket, DOWN, state);
        else if (state->ball.y < state->leftRacket.y && state->ball.x < GetScreenHeight() / 3)
            MoveRacket(&state->leftRacket, UP, state);

        if (IsKeyDown(KEY_UP))
            MoveRacket(&state->rightRacket, UP, state);
        else if (IsKeyDown(KEY_DOWN))
            MoveRacket(&state->rightRacket, DOWN, state);

        if (state->leftScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGV;
        }
        break;

    case GAMEPLAYM:
        if (IsKeyPressed(KEY_G))
        {
            *currentScreen = PAUSEM;
        }

        if ((state->ball.x >= 1150 && state->ball.x <= 1200) &&
            ((state->ball.y >= 850 && state->ball.y <= 950) || (state->ball.y >= 50 && state->ball.y <= 150)))
        {
            state->ball.y = (state->ball.y < 200) ? 800 : 200;
        }

        if (CheckCollisionCircleRec(state->ball, state->ballradius, state->OBC))
            state->xx = -state->xx;

        if (state->ball.y > state->leftRacket.y && state->ball.x < GetScreenHeight() / 2)
            MoveRacket(&state->leftRacket, DOWN, state);
        else if (state->ball.y < state->leftRacket.y && state->ball.x < GetScreenHeight() / 2)
            MoveRacket(&state->leftRacket, UP, state);

        if (IsKeyDown(KEY_UP))
            MoveRacket(&state->rightRacket, UP, state);
        else if (IsKeyDown(KEY_DOWN))
            MoveRacket(&state->rightRacket, DOWN, state);

        state->OBC.y += state->zz;
        if (state->OBC.y < state->top.y || state->OBC.y > state->bottom.y)
            state->zz = -state->zz;

        if (state->leftScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGV;
        }
        break;

    case GAMEPLAYD:
        if (IsKeyPressed(KEY_G))
        {
            *currentScreen = PAUSED;
        }

        if (CheckCollisionCircleRec(state->ball, state->ballradius, state->OBC))
            state->xx = -state->xx;
        if (CheckCollisionCircleRec(state->ball, state->ballradius, state->OBCT))
            state->xx = -state->xx;

        if (state->ball.y > state->leftRacket.y && state->ball.x < GetScreenHeight())
            MoveRacket(&state->leftRacket, DOWN, state);
        else if (state->ball.y < state->leftRacket.y && state->ball.x < GetScreenHeight())
            MoveRacket(&state->leftRacket, UP, state);

        state->OBC.y += state->zz;
        if (state->OBC.y < state->top.y || state->OBC.y > state->bottom.y)
            state->zz = -state->zz;

        state->OBCT.y += state->hh;
        if (state->OBCT.y < state->top.y || state->OBCT.y > state->bottom.y)
            state->hh = -state->hh;

        if (IsKeyDown(KEY_UP))
            MoveRacket(&state->rightRacket, UP, state);
        else if (IsKeyDown(KEY_DOWN))
            MoveRacket(&state->rightRacket, DOWN, state);

        if (state->leftScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGL;
        }
        else if (state->rightScore >= 11 && abs(state->leftScore - state->rightScore) >= 2)
        {
            state->winner = (state->leftScore > state->rightScore) ? 1 : 2;
            state->leftScore = state->rightScore = 0;
            *currentScreen = ENDINGV;
        }
        break;

    case PAUSEF:
        if (IsKeyPressed(KEY_C))
        {
            *currentScreen = GAMEPLAYF;
        }
        else if (IsKeyPressed(KEY_B))
        {
            *currentScreen = NIVEAUF;
            state->leftScore = 0;
            state->rightScore = 0;
        }
        break;

    case PAUSEM:
        if (IsKeyPressed(KEY_C))
        {
            *currentScreen = GAMEPLAYM;
        }
        else if (IsKeyPressed(KEY_B))
        {
            *currentScreen = NIVEAUF;
            state->leftScore = 0;
            state->rightScore = 0;
        }
        break;

    case PAUSED:
        if (IsKeyPressed(KEY_C))
        {
            *currentScreen = GAMEPLAYD;
        }
        else if (IsKeyPressed(KEY_B))
        {
            *currentScreen = NIVEAUF;
            state->leftScore = 0;
            state->rightScore = 0;
        }
        break;

    case PAUSEMUL:
        if (IsKeyPressed(KEY_C))
        {
            *currentScreen = GAMEPLAYMUL;
        }
        else if (IsKeyPressed(KEY_B))
        {
            *currentScreen = MODE;
            state->leftScore = 0;
            state->rightScore = 0;
        }
        break;

    case ENDWIN:
    case ENDLOSE:
        if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE))
        {
            *currentScreen = TITLE;
        }
        break;
    case ENDINGV:
    case ENDINGL:
        break;
    }
}
