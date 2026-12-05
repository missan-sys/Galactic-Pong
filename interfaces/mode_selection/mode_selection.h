#ifndef MODE_SELECTION_H
#define MODE_SELECTION_H

#include "raylib.h"

void DrawModeSelectionScreen(
    const Texture2D *bgTexture,
    const Texture2D *soloTexture,
    const Texture2D *multiplayerTexture,
    int selectedMode
);

#endif
