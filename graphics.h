#pragma once

#include "game.h"

#define WINDOW_HEIGHT 800
#define WINDOW_WIDTH 600
#define SIDE_MENU_WIDTH 200

#define GAME_HEIGHT WINDOW_HEIGHT
#define GAME_WIDTH (WINDOW_WIDTH - SIDE_MENU_WIDTH)
#define DISPLAY_ROWS (ROWS - 4)

#define DRAW_GRID_LINES
#undef DRAW_GRID_LINES

void      graphics_init();
controls  graphics_controls_get();
void      graphics_draw(const Game* game);
int       graphics_should_close();
float     graphics_frametime();
void      graphics_close();
