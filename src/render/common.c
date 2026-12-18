#include "crawlengine/util/util.h"
#include "crawlengine/util/logger.h"
#include "crawlengine/render/common.h"
#include "crawlengine/core/common.h"

#include <ncurses.h>


static struct {
	WINDOW* root;
	unsigned short width, height;
	unsigned short cx, cy;
	unsigned int interval;
} state;

WINDOW* root( void ) {
	return state.root;
}

int renderInit ( void ) {
	state.root = initscr();
	state.width = getmaxx(state.root);
	state.height = getmaxy(state.root);
	nodelay(state.root, TRUE);
	set_escdelay(25);
	noecho();
	keypad(state.root, TRUE);
	cbreak();
	curs_set ( 0 );
	scrollok(state.root, FALSE);
	elog("[RENDER] ::init\n");
	return 0;
}

void renderUpdateInterval ( unsigned int ms ) {
	state.interval = ms;
	elog("[RENDER] updateInterval set to %d ms\n", ms);
}

void renderTerminate ( void ) {
	endwin();
	elog("[RENDER] ::terminate\n");
	return;
}

void renderResize ( void ) {
	if (state.root == NULL) return;
	getmaxyx ( state.root, state.height, state.width );
	werase ( state.root );
}

void renderPoint( unsigned short x, unsigned short y, char c ) {
	mvwaddch( state.root, y, x, c );
}

void renderClear ( void ) {
	if (state.root == NULL) return;
	werase ( state.root );
}

void renderRedraw( void ) {
	if (state.root == NULL) return;
	wnoutrefresh ( state.root );
	touchwin ( state.root );
	doupdate ( );
}

void renderWait ( void ) {
	napms ( state.interval );
}
void renderCursor (unsigned short x, unsigned short y) {
	if (state.width == 0 || state.height == 0) return;
	state.cx = CLAMP(x, 0, state.width - 1);
	state.cy = CLAMP(y, 0, state.height - 1);
}
void renderGetSize ( unsigned short * pw, unsigned short * ph ) {
	if (state.root == NULL) return;
	getmaxyx(state.root, state.height, state.width);
	if (pw) *pw = state.width;
	if (ph) *ph = state.height;
}
