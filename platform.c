#include "platform.h"

#include <stdio.h>
#include <raylib.h>

#include "game.h"

static void draw_ui() {
  // Side menu border
  DrawLine(WINDOW_WIDTH - SIDE_MENU_WIDTH, 0, WINDOW_WIDTH - SIDE_MENU_WIDTH, WINDOW_HEIGHT, BLACK);

#ifdef DRAW_GRID_LINES
  // Horizontal game.grid lines
  for (int i = 0; i < ROWS; ++i)
    DrawLine(0, i * (GAME_HEIGHT / ROWS), GAME_WIDTH, i * (GAME_HEIGHT / ROWS), BLACK);

  // Vertical game.grid lines
  for (int i = 0; i < COLS; ++i)
    DrawLine(i * (GAME_WIDTH / COLS), 0, i * (GAME_WIDTH / COLS), GAME_HEIGHT, BLACK);
#endif
}

static void draw_single_block(int col, int row, Color color) {
  DrawRectangle(
      col * (GAME_WIDTH/COLS),
      GAME_HEIGHT - (row + 1) * (GAME_HEIGHT / DISPLAY_ROWS),
      GAME_WIDTH/COLS,
      GAME_HEIGHT/DISPLAY_ROWS,
      color);
  int gap = 10;
  DrawRectangle(
      col * (GAME_WIDTH/COLS) + gap,
      GAME_HEIGHT - (row + 1) * (GAME_HEIGHT / DISPLAY_ROWS) + gap,
      GAME_WIDTH/COLS - 2*gap,
      GAME_HEIGHT/DISPLAY_ROWS - 2*gap,
      GRAY);
  DrawRectangleLines(
      col * (GAME_WIDTH/COLS),
      GAME_HEIGHT - (row + 1) * (GAME_HEIGHT / DISPLAY_ROWS),
      GAME_WIDTH/COLS,
      GAME_HEIGHT/DISPLAY_ROWS,
      WHITE);
}

static void draw_stack(const Game* game) {
  for (unsigned int i = 0; i < sizeof(game->grid); ++i) {
    int x = i / ROWS;
    int y = i % ROWS;
    if (game->grid[x][y] == 0) continue;

    draw_single_block(x, y, BLUE);
  }
}

static void draw_side_menu(const Game* game) {
  // Draw active piece coordinates
  char buffer[32];
  snprintf(buffer, sizeof(buffer), "(%d, %d)", game->active_piece.x, game->active_piece.y);
  DrawText(buffer, GAME_WIDTH + 10, 10, 40, BLACK);

  // Draw game score
  snprintf(buffer, sizeof(buffer), "Score: %u", game->score);
  DrawText(buffer, GAME_WIDTH + 10, 60, 40, BLACK);
}

static void draw_active_piece(const Game *game) {
  const unsigned char *blocks = get_shape(game->active_piece.shape, game->active_piece.rotation);
  for (int i = 0; i < 16; ++i) {
    unsigned char block = blocks[i];
    if (block == 1)
      draw_single_block(game->active_piece.x + i % 4, game->active_piece.y + 3 - (i / 4), RED);
  }
}

static void draw_state_playing(const Game *game) {
  draw_ui();

  draw_stack(game);

  draw_active_piece(game);

  draw_side_menu(game);
}

static void draw_state_gameover(const Game *game) {
  draw_ui();
  draw_stack(game);
  draw_side_menu(game);

  // Draw blocks filling up from the bottom based on anim percentage v1
  /*
     float anim_completion_percentage = game->time_since_gameover / GAMEOVER_ANIMATION_DURATION;
     if (anim_completion_percentage > 1)
     anim_completion_percentage = 1;
     int max_y = anim_completion_percentage * DISPLAY_ROWS;
     for (int y = 0; y < max_y; ++y)
     for (int x = 0; x < COLS; ++x)
     draw_single_block(x, y, BLUE);
     */

  // Draw blocks filling up from the bottom based on anim percentage v2
  float anim_completion_percentage = game->time_since_gameover / GAMEOVER_ANIMATION_DURATION;
  if (anim_completion_percentage > 1)
    anim_completion_percentage = 1;
  int max_block = anim_completion_percentage * DISPLAY_ROWS * COLS;
  for (int i = 0; i < max_block; ++i)
    draw_single_block(i % COLS, i / COLS, BLUE);

  DrawRectangle(
      WINDOW_WIDTH / 4 - 40,
      WINDOW_HEIGHT / 2 - 10,
      230,
      60,
      RAYWHITE);

  char buffer[64];
  snprintf(buffer, sizeof(buffer), "Game Over");
  DrawText(buffer, WINDOW_WIDTH / 4 - 30, WINDOW_HEIGHT / 2, 40, BLACK);
}

void platform_draw(const Game *game) {
  BeginDrawing();
  {
    ClearBackground(RAYWHITE);

    switch (game->state) {
      case PLAYING:
        draw_state_playing(game);
        break;
      case GAME_OVER:
        draw_state_gameover(game);
        break;
    }
  }
  EndDrawing();
}

controls platform_controls_get() {
  controls c = {0};

  // Track player left/right controls
  if (IsKeyDown(KEY_LEFT)) c.movement = -1;
  if (IsKeyDown(KEY_RIGHT)) c.movement = 1;
  //if (IsKeyDown(KEY_LEFT) && IsKeyDown(KEY_RIGHT)) c.chosen_movement = 0;

  // Track player rotation controls
  if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_UP)) c.is_rotating = 1;

  // Track instant down controls
  if (IsKeyPressed(KEY_SPACE)) c.instant_down = 1;

  // Track player speedup controls
  if (IsKeyDown(KEY_DOWN)) c.is_speedup = 1;

  if (IsKeyPressed(KEY_ENTER)) c.restart = 1;

  return c;
}

void platform_init() {
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "raylib tetris");
  SetTargetFPS(FPS);
}

int platform_should_close() {
  return WindowShouldClose();
}

float platform_frametime() {
  return GetFrameTime();
}

void platform_close() {
  CloseWindow();
}
