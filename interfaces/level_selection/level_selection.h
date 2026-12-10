#ifndef LEVEL_SELECTION_H
#define LEVEL_SELECTION_H

#include "raylib.h"
#include "model.h"

void DrawLevelSelectionScreen(
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *easyTexture,
    const Texture2D *mediumTexture,
    const Texture2D *hardTexture
);

#endif