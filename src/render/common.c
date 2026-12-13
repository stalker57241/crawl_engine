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
	getmaxyx(state.root, state.height, state.width);
	werase(state.root);
}

void renderPoint( unsigned short x, unsigned short y, char c ) {
	mvwaddch( state.root, y, x, c );
}

void renderClear ( void ) {
	if (state.root == NULL) return;
	werase( state.root );
	wnoutrefresh ( state.root );
}

void renderRefresh ( void ) {
	if (state.root == NULL) return;
	wmove ( state.root, state.cy, state.cx );
}

void renderRedraw( void ) {
	if (state.root == NULL) return;
	doupdate();
}

void renderWait ( void ) {
	napms ( state.interval );
}
void renderCursor (unsigned short x, unsigned short y) {
	state.cx = CLAMP(x, 0, state.width);
	state.cy = CLAMP(y, 0, state.height);
}
void renderGetSize ( unsigned short * pw, unsigned short * ph ) {
	renderResize();
	if (pw) *pw = state.width;
	if (ph) *ph = state.height;
}
