#pragma once

#define COLS 10
#define ROWS 24

#define TICK_INTERVAL 0.250

typedef enum {
  PLAYING,
  GAME_OVER
} STATE;

typedef struct {
  int movement;
  int is_rotating;
  int is_speedup;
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
} Game;

const unsigned char *get_shape(int shape, int rotation);

Game  game_create();
void  game_update_tick(Game *game, float dt, controls ctrls);
