#ifndef CONTROLLER_H
#define CONTROLLER_H

#include "model.h"

void HandleGameLogic(GameState *state, GameScreen currentScreen);

void HandleInput(
    GameState *state,
    GameScreen *currentScreen,
    bool *pause,
    Music music,
    int *selectedMode
);

#endif
