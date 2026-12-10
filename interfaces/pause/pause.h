#ifndef PAUSE_H
#define PAUSE_H

#include "model.h"

// Update the currently selected pause option.
// 0 = Resume, 1 = Restart, 2 = Main Menu.
void SetPauseSelection(int selection);

void DrawPauseScreen(
    GameScreen currentScreen,
    const Texture2D *bgTexture,
    const Texture2D *hTexture,
    const Texture2D *nTexture,
    const Texture2D *gTexture
);

#endif
