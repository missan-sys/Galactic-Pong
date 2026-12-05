
#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include "model.h"

void DrawCourtAndBorders(const GameState *state);
void DrawScore(const GameState *state);
void DrawBallAndRackets(const GameState *state);
void DrawObstacles(const GameState *state, GameScreen screen);

void DrawBackground(
    GameScreen screen,
    const Texture2D *bg,
    const Texture2D *h,
    const Texture2D *n,
    const Texture2D *g);

void DrawGameScreen(
    const GameState *state,
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *hTexture,
    const Texture2D *nTexture,
    const Texture2D *gTexture);

#endif
