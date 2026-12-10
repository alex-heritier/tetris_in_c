#pragma once

#define COLS 10
#define ROWS 24
#define DISPLAY_ROWS (ROWS - 4)

#define TICK_INTERVAL 0.250
#define GAMEOVER_ANIMATION_DURATION 2.5

#define FPS 60
#define TICK_HZ 120

typedef enum {
  PLAYING,
  GAME_OVER,
} STATE;

typedef struct {
  int movement;
  int is_rotating;
  int is_speedup;
  int restart;
  int instant_down;
} controls;

typedef struct {
  int x;
  int y;
  int shape;
  int rotation;
} Tetronimo;

typedef struct {
  unsigned char grid[COLS][ROWS];
  unsigned int score;
  STATE state;
  Tetronimo active_piece;
  float time_since_gameover;
} Game;

const unsigned char *get_shape(int shape, int rotation);

Game  game_create();
void  game_update(Game *game, float dt, controls ctrls);
