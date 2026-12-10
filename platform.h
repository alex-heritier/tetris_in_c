#pragma once

#include "game.h"

#define WINDOW_HEIGHT 800
#define WINDOW_WIDTH 600
#define SIDE_MENU_WIDTH 200

#define GAME_HEIGHT WINDOW_HEIGHT
#define GAME_WIDTH (WINDOW_WIDTH - SIDE_MENU_WIDTH)

#define DRAW_GRID_LINES
#undef DRAW_GRID_LINES

void      platform_init();
controls  platform_controls_get();
void      platform_draw(const Game* game);
int       platform_should_close();
float     platform_frametime();
void      platform_close();
