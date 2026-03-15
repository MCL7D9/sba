#include <ncurses.h>

struct pos {
	int x;
	int y;
}



void init(void)
{
	initscr();
	noecho()
	cbreak();
}


