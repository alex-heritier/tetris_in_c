#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "graphics.h"

int main() {
  printf("Tetris\n");

  Game game = game_create();

  graphics_init();

  while (!graphics_should_close()) {
    float dt = graphics_frametime();
    const controls ctrls = graphics_controls_get();

    game_update_tick(&game, dt, ctrls);
    graphics_draw(&game);
  }

  graphics_close();
}
