#ifndef MODEL_H
#define MODEL_H

#include "raylib.h"
#include <stdio.h>
#include <stdlib.h>

#define CALIBER 20

typedef enum GameScreen {
    TITLE = 0, NIVEAUF, NIVEAUM, NIVEAUD, MODE,
    GAMEPLAYF, GAMEPLAYM, GAMEPLAYD, GAMEPLAYMUL,
    ENDINGV, ENDINGL, PAUSEF, PAUSEM, PAUSED, PAUSEMUL, HOW, ENDWIN,
    ENDLOSE
} GameScreen;

typedef enum Direction { UP = 0, DOWN } Direction;

typedef struct {
    Rectangle screen;
    Rectangle playableBorder;
    Rectangle top;
    Rectangle bottom;
    Vector2 ball;
    Rectangle leftRacket;
    Rectangle rightRacket;
    Rectangle OBC;
    Rectangle OBCT;
    int rightScore;
    int leftScore;
    int scoreWidth;
    int winner;
    int ballradius;
    float vitesse;
    float xx;
    float yy;
    int zz;
    int hh;
} GameState;

// Fonctions logiques du jeu
void InitializeElements(GameState *state);
void ServeBall(GameState *state);
void MoveBall(GameState *state);
void BallAndRacket(GameState *state);
void CollisionWithBorders(GameState *state);
void UpdateScore(GameState *state);
void MoveRacket(Rectangle *pRacket, Direction pDir, const GameState *state);

// Textures partagées
extern Texture2D hTexture;
extern Texture2D nTexture;
extern Texture2D gTexture;
extern Texture2D mTexture;

// Fonctions de gestion des textures
void LoadAllTextures();
void UnloadAllTextures();

#endif
