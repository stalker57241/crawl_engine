#include "crawlengine/util/logger.h"

#include <ncurses.h>
#include <stdlib.h>


#include "crawlengine/core/common.h"
#include "crawlengine/ui/common.h"
#include "crawlengine/render/common.h"
#include "ui.h"


struct {
	struct WindowNode* root;
	size_t count;
} state = {NULL, 0};

struct WindowNode* findWindow(cwindow_t index) {
	int i = state.count - 1;
	for (struct WindowNode* node = state.root; node; node = node->next) {
		if (i == index) return node;
		i--;
	}
	return NULL;
}
static int uiGrabRoot ( void ) {
	struct WindowNode* rootwin = malloc(sizeof(struct WindowNode));
	if (!rootwin) return -1;
	rootwin->window = root();
	rootwin->parent = NULL;
	rootwin->next = NULL;
	state.root = rootwin;
	state.count++;
	return 0;
}
int uiInit ( void ) {
	state.root = NULL;
	state.count = 0;
	if (uiGrabRoot() != 0) return -1;
	elog("[UI] ::init\n");
	return 0;
}

void uiClearWindows( void ) {
	struct WindowNode* node = state.root;
	while (node) {
		struct WindowNode* next = node->next;
		if (node->parent != NULL && node->window != NULL) {
			delwin(node->window);
		}
		free(node);
		node = next;	
	}
	state.count = 0;
	uiGrabRoot();
}

void uiTerminate ( void ) {
	uiClearWindows();
	elog("[UI] ::terminate\n");
	return;
}

static WINDOW* makeWindow(WINDOW* parent, int w, int h, int ox, int oy) {
	return derwin(parent, h, w, oy, ox);
}

int uiNewWindow(cwindow_t* out, cwindow_t parent, int w, int h, int ox, int oy) {
	if (parent >= state.count) return -1;
	struct WindowNode* parentnode = findWindow(parent);
	if (!parentnode || !parentnode->window) return -1;
	
	WINDOW* win = makeWindow(parentnode->window, w, h, ox, oy);
	if (!win) return -1;

	struct WindowNode* node = malloc(sizeof(struct WindowNode));
	if (!node) {
		delwin(win);
		return -1;
	}
	node->parent = parentnode;
	node->window = win;
	node->next = state.root;
	
	state.root = node;
	
	if (out) *out = state.count;
	state.count++;
	return 0;
}

void uiWindowResize(cwindow_t window, int w, int h, int ox, int oy) {
	struct WindowNode* node = findWindow(window);
	if (!node) return;
	if (!node->parent) return;
	
	delwin(node->window);
	node->window = makeWindow(node->parent->window, w, h, ox, oy);
}

void uiRefresh(cwindow_t window) {
	if (window >= state.count) return;
	struct WindowNode* node = findWindow(window);
	if (!node || !node->window) return;
	if (node->parent) wsyncup(node->window);
	wnoutrefresh(node->window);
}
