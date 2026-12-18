#define _POSIX_C_SOURCE 199309L

#include <stddef.h>
#include <string.h>
#include <stdbool.h>
#include <stdio.h>
#include <ncurses.h>
#include <time.h>

#include "crawlengine/util/logger.h"
#include "crawlengine/ui/common.h"
#include "crawlengine/render/common.h"
#include "crawlengine/ecs/common.h"

#include "crawlengine/core/input.h"
#include "crawlengine/core/common.h"

#include "core.h"

extern int preinit ( int argc, const char* const argv[] );

extern void renderWait ( void );

static struct {
	bool working:1;
	updatecb update;
	inputcb input;
	drawcb draw;
	resizecb resize;
	terminatecb terminate;

	struct Payload payload;

	const struct Scene* nextScene;
} state;

bool isWorking ( void ) {
	return state.working;
}

int engineInit ( const char* logfile ) {
	if (loggerInit( logfile ) != 0) return -1;
	if (renderInit() != 0) return -1;
	if (uiInit() != 0) return -1;
	ecsInit();
	elog("[ENGINE] ecs::init\n");
	state.draw = NULL;
	state.input = NULL;
	state.resize = NULL;
	state.update = NULL;
	state.terminate = NULL;
	state.working = true;
	state.nextScene = NULL;

	elog("[ENGINE] ::init\n");
	return 0;
}
void engineTerminate ( void ) {
	ecsShutdown();
	elog("[ENGINE] ecs::terminate\n");
	uiTerminate();
	renderTerminate();
	loggerTerminate();
	return;
}

void engineSetShouldPlay( bool status ) {
	state.working = status;
}

void engineSetPayload ( void* payload ) {
	state.payload.ptr = payload;
}

void engineSetInput ( void (*handler)( int key, struct Payload* ) ) {
	state.input = handler;
}

void engineSetUpdate ( void (*handler)( struct Payload* ) ) {
	state.update = handler;
}

void engineSetDraw ( void (*handler)( struct Payload* ) ) {
	state.draw = handler;
}

void engineSetResize ( void (*handler)( struct Payload* ) ) {
	state.resize = handler;
}
void engineSetTerminate ( void (*handler)( struct Payload* ) ) {
	state.terminate = handler;
}

static void loadScene( void ) {
	const struct Scene* scene = state.nextScene;
	engineSetPayload(scene->payload);
	renderGetSize(&state.payload.width, &state.payload.height);
	engineSetDraw(scene->draw);
	engineSetUpdate(scene->update);
	engineSetInput(scene->input);
	engineSetResize(scene->resize);
	engineSetTerminate(scene->terminate);
	if (scene->init) scene->init(&state.payload);
	elog("[CORE] ::loadScene\n");
}

void engineLoadScene( const struct Scene* scene ) {
	state.nextScene = scene;
}

static const char* catchLogger ( int argc, const char* const argv[] ) {
	bool nextlogger = false;
	for (int i = 1 ; i < argc; i++) {
		if (!strcmp(argv[i], "--log")) {
			nextlogger = 1;
			continue;
		}
		if (!nextlogger) continue;
		return argv[i];
	}
	return NULL;
}
static int pollKey(void) {
	int ch = getch();
	if (ch == ERR) return CRAWL_KEY_NONE;
	switch (ch)
	{
	case KEY_UP:		return CRAWL_KEY_UP;
	case KEY_DOWN:		return CRAWL_KEY_DOWN;
	case KEY_LEFT:		return CRAWL_KEY_LEFT;
	case KEY_RIGHT:		return CRAWL_KEY_RIGHT;
	case KEY_ENTER:
	case '\r':
	case '\n':			return CRAWL_KEY_ENTER;
	case KEY_BACKSPACE:
	case 127:
	case '\b':			return CRAWL_KEY_BACKSPACE;
	case KEY_RESIZE:	return CRAWL_KEY_RESIZE;
	default:
		if (ch >= ' ' && ch <= 126) return ch;
		return CRAWL_KEY_UNKNOWN;
	}
}
static double getNowSeconds ( void ) {
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (double) ts.tv_sec + (double) ts.tv_nsec * 1e-9;
}
int main( int argc, const char* const argv[] ) {
	const char* loggerpath = catchLogger(argc, argv);
	if (engineInit( loggerpath ? loggerpath : "crawl.log" ) != 0) {
		fprintf(stderr, "Failed to init engine\n");
		return -1;
	}
	int status = preinit ( argc, argv );
	if (status != 0) {
		elog("[ENGINE] ::main -> Failed to preinit\n");
		state.working = false;
	}
	double last_time = getNowSeconds();
	int key;
	while (state.working) {
		double now = getNowSeconds();
		state.payload.delta = MIN(now - last_time, 0.1);
		last_time = now;
		

		if ( state.nextScene != NULL ) {
			if ( state.terminate ) state.terminate ( &state.payload );
			loadScene();
			state.nextScene = NULL;
		}
		while ((key = pollKey()) != CRAWL_KEY_NONE) {
			if (key == CRAWL_KEY_RESIZE) {
				renderGetSize ( &state.payload.width, &state.payload.height );
				if (state.resize)
					state.resize ( &state.payload );
			}
			else if (state.input) {
				state.input ( key, &state.payload );
			}
		}

		if ( state.update ) state.update ( &state.payload );

		renderClear ( );

		if ( state.draw ) state.draw ( &state.payload );

		renderRedraw ( );
		renderWait ( );
	}
	if ( state.terminate ) state.terminate ( &state.payload );

	engineTerminate();
	return status;
} 