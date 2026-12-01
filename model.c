#include "model.h"
#include <math.h>

void InitializeElements(GameState *state)
{
    state->screen = (Rectangle){0, 0, GetScreenWidth(), GetScreenHeight()};
    state->playableBorder = (Rectangle){CALIBER, CALIBER, state->screen.width - (4 * CALIBER), state->screen.height - (4 * CALIBER)};
    state->top = (Rectangle){state->screen.x, state->screen.y, state->playableBorder.width, state->playableBorder.y};
    state->bottom = (Rectangle){state->screen.x, state->playableBorder.height + CALIBER, state->screen.width, state->screen.y};

    state->ball = (Vector2){5 * CALIBER, state->playableBorder.height};
    state->leftRacket = (Rectangle){state->playableBorder.x + CALIBER, state->playableBorder.height / 2, CALIBER, 5 * CALIBER};
    state->rightRacket = (Rectangle){state->playableBorder.width - CALIBER, state->playableBorder.height / 2, CALIBER, 5 * CALIBER};
    state->OBC = (Rectangle){state->playableBorder.x + CALIBER * 20, state->playableBorder.height / 2, CALIBER, 5 * CALIBER};
    state->OBCT = (Rectangle){state->playableBorder.x + CALIBER * 30, state->playableBorder.height / 2, CALIBER, 5 * CALIBER};

    state->scoreWidth = MeasureText("00", 60);
    state->rightScore = 0;
    state->leftScore = 0;
    state->winner = 0;
    state->ballradius = 10;
    state->xx = CALIBER / 2;
    state->yy = CALIBER / 2;
    state->zz = CALIBER / 2;
    state->hh = CALIBER / 3;
}

// Sert la balle au centre de la zone de jeu
void ServeBall(GameState *state)
{
    state->ball.x = state->playableBorder.width / 2;
    state->ball.y = state->playableBorder.width / 2;
}

// Met à jour la position de la balle
void MoveBall(GameState *state)
{
    state->ball.x += state->xx * state->vitesse;
    state->ball.y += state->yy;
}

// Calcule l'effet de rebond selon la zone touchée de la raquette
void HandleRacketCollision(GameState *state, Rectangle racket, bool isLeft)
{
    float center = racket.y + racket.height / 2;
    float offset = (state->ball.y - center) / (racket.height / 2);

    // Direction verticale modifiée selon la position du rebond
    state->yy = offset * state->vitesse;

    // Inverser la direction horizontale
    state->xx = (isLeft ? 1.0f : -1.0f) * fabsf(state->xx);

    // Augmenter légèrement la vitesse
    state->vitesse += 0.1f;
}

// Gère les collisions entre la balle et les raquettes
void BallAndRacket(GameState *state)
{
    if (CheckCollisionCircleRec(state->ball, state->ballradius, state->leftRacket) &&
        state->ball.x < state->leftRacket.x + state->leftRacket.width)
    {
        HandleRacketCollision(state, state->leftRacket, true);
    }
    else if (CheckCollisionCircleRec(state->ball, state->ballradius, state->rightRacket) &&
             state->ball.x > state->rightRacket.x - state->rightRacket.width)
    {
        HandleRacketCollision(state, state->rightRacket, false);
    }

    // Ralentir la balle légèrement au centre (optionnel)
    if (fabsf(state->ball.x - GetScreenWidth() / 2.0f) < 1.0f)
    {
        state->xx *= 0.5f;
    }
}

// Déplace une raquette vers le haut ou le bas si possible
void MoveRacket(Rectangle *racket, Direction dir, const GameState *state)
{
    int step = (dir == UP) ? -CALIBER / 2 : CALIBER / 2;

    Rectangle newPos = *racket;
    newPos.y += step;

    // Vérifier les collisions avec les bords
    if (CheckCollisionRecs(newPos, state->top) || CheckCollisionRecs(newPos, state->bottom))
        return;

    racket->y += step;
}

// Gère la collision de la balle avec les bords supérieur et inférieur
void CollisionWithBorders(GameState *state)
{
    if (CheckCollisionCircleRec(state->ball, state->ballradius, state->top) ||
        CheckCollisionCircleRec(state->ball, state->ballradius, state->bottom))
    {
        state->yy = -state->yy;
    }
}

void UpdateScore(GameState *state)
{
    if (state->ball.x < state->screen.x)
    {
        ++state->rightScore;
        ServeBall(state);
    }
    else if (state->ball.x > state->screen.width)
    {
        ++state->leftScore;
        ServeBall(state);
    }
}
