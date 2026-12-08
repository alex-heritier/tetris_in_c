#include "graphics.h"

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
  for (int i = 0; i < sizeof(game->grid); ++i) {
    int x = i / ROWS;
    int y = i % ROWS;
    if (game->grid[x][y] == 0) continue;

    draw_single_block(x, y, BLUE);
  }
}

static void draw_side_menu(const Game* game) {
  char buffer[32];

  // Draw active piece coordinates
  snprintf(buffer, sizeof(buffer), "(%d, %d)", game->active_piece.x, game->active_piece.y);
  DrawText(buffer, GAME_WIDTH + 10, 10, 40, BLACK);

  // Draw game.score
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

void draw_state_playing(const Game *game) {
  draw_ui();

  draw_stack(game);

  draw_active_piece(game);

  draw_side_menu(game);
}

void draw_state_gameover(const Game *game) {
  char buffer[64];
  snprintf(buffer, sizeof(buffer), "You Have Lost");
  DrawText(buffer, WINDOW_WIDTH / 3, WINDOW_HEIGHT / 2, 40, BLACK);
}

void graphics_draw(const Game *game) {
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

controls graphics_controls_get() {
  controls c = {0};

  // Track player left/right controls
  if (IsKeyDown(KEY_LEFT)) c.movement = -1;
  if (IsKeyDown(KEY_RIGHT)) c.movement = 1;
  //if (IsKeyDown(KEY_LEFT) && IsKeyDown(KEY_RIGHT)) c.chosen_movement = 0;

  // Track player rotation controls
  if (IsKeyPressed(KEY_R) || IsKeyPressed(KEY_UP)) c.is_rotating = 1;

  // Track player speedup controls
  if (IsKeyDown(KEY_DOWN)) c.is_speedup = 1;

  return c;
}

void graphics_init() {
  InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "raylib tetris");
  SetTargetFPS(30);
}

int graphics_should_close() {
  return WindowShouldClose();
}

float graphics_frametime() {
  return GetFrameTime();
}

void graphics_close() {
  CloseWindow();
}
