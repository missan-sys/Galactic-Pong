#ifndef VIEW_H
#define VIEW_H

#include "model.h"

#define COLOR_DEEP_SPACE      (Color){10, 10, 26, 255}
#define COLOR_NEON_BLUE       (Color){0, 240, 255, 255}
#define COLOR_COSMIC_PURPLE   (Color){157, 0, 255, 255}
#define COLOR_STARLIGHT       (Color){224, 247, 250, 255}
#define COLOR_SUPERNOVA       (Color){255, 77, 166, 255}
#define COLOR_DARK_MATTER     (Color){0, 0, 51, 255}

void DrawTitleScreen(const Texture2D *bgTexture);
void DrawHowToPlayScreen(const Texture2D *bgTexture);
void DrawModeSelectionScreen(const Texture2D *bgTexture);
void DrawLevelSelectionScreen(GameScreen currentScreen, const Texture2D *bgTexture);
void DrawPauseScreen(GameScreen currentScreen, const Texture2D *bgTexture,
                    const Texture2D *hTexture, const Texture2D *nTexture,
                    const Texture2D *gTexture);
void DrawEndScreen(GameScreen currentScreen, const Texture2D *mTexture);

void DrawCourtAndBorders(const GameState *state);
void DrawScore(const GameState *state);
void DrawBallAndRackets(const GameState *state);
void DrawObstacles(const GameState *state, GameScreen screen);
void DrawBackground(GameScreen screen, const Texture2D *bg, const Texture2D *h, const Texture2D *n, const Texture2D *g);
void DrawGameScreen(const GameState *state, GameScreen currentScreen,
                    const Texture2D *bgTexture, const Texture2D *hTexture,
                    const Texture2D *nTexture, const Texture2D *gTexture);
#endif
