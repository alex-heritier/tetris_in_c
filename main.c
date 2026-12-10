#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "platform.h"

int main() {
  printf("Tetris\n");

  Game game = game_create();

  platform_init();

  while (!platform_should_close()) {
    float dt = platform_frametime();
    const controls ctrls = platform_controls_get();

    game_update(&game, dt, ctrls);
    platform_draw(&game);
  }

  platform_close();
}
