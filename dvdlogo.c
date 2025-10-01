#include <stdio.h>
#define TB_IMPL
#include "termbox2.h"

#define LOGO_WIDTH 30
#define LOGO_HEIGHT 7

typedef struct {
    int x;
    int y;
} Point;

int main()
{
  int ret;
  ret = tb_init();
  if (ret) {
    printf("tb_init() failed with error code %d\n", ret);
    return 1;
  }

  char *logo = "⠀⠀⣸⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⣿⠀⠀⠀⢀⣾⣿⣿⣿⣿⣿⣿⣿⣿⣶⣦⡀\n⠀⢠⣿⣿⡿⠀⠀⠈⢹⣿⣿⡿⣿⣿⣇⠀⣠⣿⣿⠟⣽⣿⣿⠇⠀⠀⢹⣿⣿⣿\n⠀⢸⣿⣿⡇⠀⢀⣠⣾⣿⡿⠃⢹⣿⣿⣶⣿⡿⠋⢰⣿⣿⡿⠀⠀⣠⣼⣿⣿⠏\n⠀⣿⣿⣿⣿⣿⣿⠿⠟⠋⠁⠀⠀⢿⣿⣿⠏⠀⠀⢸⣿⣿⣿⣿⣿⡿⠟⠋⠁ \n⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⣀⣸⣟⣁⣀⣀⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀ \n⠀⣠⣴⣶⣾⣿⣿⣻⡟⣻⣿⢻⣿⡟⣛⢻⣿⡟⣛⣿⡿⣛⣛⢻⣿⣿⣶⣦⣄⡀ \n⠀⠉⠛⠻⠿⠿⠿⠷⣼⣿⣿⣼⣿⣧⣭⣼⣿⣧⣭⣿⣿⣬⡭⠾⠿⠿⠿⠛⠉⠀ \n";

  Point pos ={tb_width()/2,tb_height()/2};
  Point v = {1, 1};
  struct tb_event e;
  while(1){
    tb_peek_event(&e, 70);
    if(e.ch == 'q')break;

    pos.x += v.x;
    pos.y += v.y;
    if(pos.x >= tb_width() - LOGO_WIDTH){
      pos.x = tb_width() - LOGO_WIDTH - 1;
      v.x = v.x * -1;
    }
    else if (pos.x < 0) {
      pos.x = 1;
      v.x = v.x * -1;
    }
    if(pos.y >= tb_height() - LOGO_HEIGHT + 1){
      pos.y = tb_height() - LOGO_HEIGHT - 1;
      v.y = v.y * -1;
    }
    else if (pos.y < 0) {
      pos.y = 1;
      v.y = v.y * -1;
    }

    tb_clear();
    tb_print(pos.x, pos.y, TB_BLUE, TB_DEFAULT, logo);
    tb_present();
  }

  tb_shutdown();
  return 0;
}

