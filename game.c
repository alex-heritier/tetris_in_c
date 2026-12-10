#include "game.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>

static const unsigned char shapes[7][4][16] = {
  { // O - square
    { 0, 0, 0, 0,
      0, 1, 1, 0,
      0, 1, 1, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      0, 1, 1, 0,
      0, 1, 1, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      0, 1, 1, 0,
      0, 1, 1, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      0, 1, 1, 0,
      0, 1, 1, 0,
      0, 0, 0, 0, },
  },

  { // I - long line
    { 0, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 0, 0, },
    { 0, 0, 0, 0,
      1, 1, 1, 1,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 0, 0, },
    { 0, 0, 0, 0,
      1, 1, 1, 1,
      0, 0, 0, 0,
      0, 0, 0, 0, },
  },

  { // S - bend 1
    { 0, 1, 1, 0,
      1, 1, 0, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 1, 0,
      0, 0, 1, 0,
      0, 0, 0, 0, },
    { 0, 1, 1, 0,
      1, 1, 0, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 1, 0,
      0, 0, 1, 0,
      0, 0, 0, 0, },
  },

  { // Z - bend 2
    { 1, 1, 0, 0,
      0, 1, 1, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 0, 1, 0,
      0, 1, 1, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
    { 1, 1, 0, 0,
      0, 1, 1, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 0, 1, 0,
      0, 1, 1, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
  },

  { // T - tee
    { 0, 1, 0, 0,
      1, 1, 1, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 1, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      1, 1, 1, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      1, 1, 0, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
  },

  { // L - hook 1
    { 0, 0, 1, 0,
      1, 1, 1, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 1, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      1, 1, 1, 0,
      1, 0, 0, 0,
      0, 0, 0, 0, },
    { 1, 1, 0, 0,
      0, 1, 0, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
  },

  { // J - hook 2
    { 1, 0, 0, 0,
      1, 1, 1, 0,
      0, 0, 0, 0,
      0, 0, 0, 0, },
    { 0, 1, 1, 0,
      0, 1, 0, 0,
      0, 1, 0, 0,
      0, 0, 0, 0, },
    { 0, 0, 0, 0,
      1, 1, 1, 0,
      0, 0, 1, 0,
      0, 0, 0, 0, },
    { 0, 1, 0, 0,
      0, 1, 0, 0,
      1, 1, 0, 0,
      0, 0, 0, 0, },
  },
};

const unsigned char *get_shape(int shape, int rotation) {
  assert(shape >= 0 && shape < 7);
  assert(rotation >= 0 && rotation < 4);
  return shapes[shape][rotation];
}

static Tetronimo tetronimo_create() {
  int x = rand() % (COLS - 4);
  int shape = rand() % 7;
  Tetronimo tet = {
    .x = x,
    .y = DISPLAY_ROWS,
    .shape = shape,
    .rotation = 0,
  };
  return tet;
}

Game game_create() {
  return (Game) {
    .score = 0,
    .state = PLAYING,
    .active_piece = tetronimo_create(),
    .time_since_gameover = 0,
  };
}

static int can_place_piece(const Game *game, const Tetronimo *tetronimo) {
  const unsigned char *blocks = get_shape(tetronimo->shape, tetronimo->rotation);
  for (int i = 0; i < 16; ++i) {
    if (blocks[i] == 0) continue;

    int offset_x = i % 4;
    int offset_y = 3 - i / 4;

    int x = tetronimo->x;
    int y = tetronimo->y;

    // Out of bounds check
    if (x + offset_x < 0 || x + offset_x >= COLS) return 0;
    if (y + offset_y < 0 || y + offset_y >= ROWS) return 0;

    // Overlap check
    if (game->grid[x + offset_x][y + offset_y]) return 0;
  }

  return 1;
}

static void land_active_piece(Game *game) {
  // Place active piece in game.grid
  const unsigned char *blocks = get_shape(game->active_piece.shape, game->active_piece.rotation);
  for (int i = 0; i < 16; ++i) {
    unsigned char block = blocks[i];
    if (block == 0) continue;

    int grid_x = game->active_piece.x + (i % 4);
    int grid_y = game->active_piece.y + 3 - (i / 4);

    game->grid[grid_x][grid_y] |= block;
  }

  // Reset active piece
  game->active_piece = tetronimo_create();
  //  if (!can_place_piece(game.active_piece.x, game.active_piece.y, game.active_piece.shape, game.active_piece.rotation)) {
  //    printf("ERROR: new tetronimo spawned in an invalid position, game over son!\n");
  //    abort();
  //  }
}

static int move_active_piece(Game *game, int mov_x, int mov_y) {
  Tetronimo candidate = game->active_piece;
  candidate.x += mov_x;
  candidate.y += mov_y;

  if (!can_place_piece(game, &candidate))
    return 0;

  game->active_piece = candidate;

  return 1;
}

static void handle_filled_rows(Game *game) {
  for (int y = ROWS - 1; y >= 0; --y) {
    int sum = 0;

    for (int x = 0; x < COLS; ++x)
      sum += game->grid[x][y];

    if (sum == COLS) {
      for (int x = 0; x < COLS; ++x) {
        // Move the game.grid down to overwrite the filled rows
        memmove(&game->grid[x][y], &game->grid[x][y + 1], sizeof(game->grid[0][0]) * (ROWS - 1 - y));

        // Erase the top row that the game.grid shifted down and out of
        game->grid[x][ROWS - 1] = 0;
      }

      game->score += 1;
    }
  }
}

// Game over rules are altered a bit.
// Game over in this version is when a piece lands touching or passing through the ceiling.
static int detect_game_over(const Game *game) {
  int sum = 0;
  for (int x = 0; x < COLS; ++x)
    sum += game->grid[x][ROWS - 1];

  if (sum != 0)
    return 1;

  return 0;
}

static void rotate_active_piece(Game *game) {
  Tetronimo candidate = game->active_piece;
  candidate.rotation = (candidate.rotation + 1) % 4;

  if (!can_place_piece(game, &candidate)) {
    printf("Attempted rotation stopped - would collide with game.grid block\n");
    return;
  }

  game->active_piece = candidate;
}

static void update_tick(Game *game) {
  if (game->state == GAME_OVER) return;

  if (!move_active_piece(game, 0, -1))
    land_active_piece(game);

  handle_filled_rows(game);

  if (detect_game_over(game)) {
    printf("GAME OVER\n");
    game->state = GAME_OVER;
  }
}

static void run_tick(Game *game, controls ctrls, unsigned int tick, float dt) {
  const int fall_freq = 20;
  const int move_freq = 4;

  switch (game->state) {
    case PLAYING:

      if (tick % (fall_freq / (ctrls.is_speedup ? 4 : 1)) == 0)
        update_tick(game);

      if (tick % move_freq == 0)
        move_active_piece(game, ctrls.movement, 0);

      break;

    case GAME_OVER:

      if (ctrls.restart && game->time_since_gameover >= GAMEOVER_ANIMATION_DURATION)
        *game = game_create();

      game->time_since_gameover += dt;

      break;
  }
}

void game_update(Game *game, float dt, controls ctrls) {
  static int tick = 0;
  static float accumulator = 0;

  if (ctrls.is_rotating)
    rotate_active_piece(game);

  if (ctrls.instant_down)
    while (move_active_piece(game, 0, -1)) {}

  const float HZ = (1.0 / TICK_HZ);

  while (accumulator >= HZ) {
    run_tick(game, ctrls, tick, HZ);
    tick++;
    tick = tick % TICK_HZ;
    accumulator -= HZ;
  }

  accumulator += dt;
}
