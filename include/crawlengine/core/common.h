#ifndef CRAWL_ENGINE_CORE_H
#define CRAWL_ENGINE_CORE_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "crawlengine/util/util.h"


struct Payload {
	unsigned short width, height;
	void *ptr;
	double delta;
};

typedef void (*initcb)(struct Payload*);
typedef void (*updatecb)(struct Payload*);
typedef void (*inputcb)(int key, struct Payload*);
typedef void (*drawcb)(struct Payload*);
typedef void (*resizecb)(struct Payload*);
typedef void (*terminatecb)(struct Payload*);

struct Scene {
	initcb init;
	resizecb resize;
	inputcb input;
	updatecb update;
	drawcb draw;
	terminatecb terminate;
	void* payload;	
};

int engineInit ( const char* logfile );
void engineTerminate ( void );

void engineSetShouldPlay( bool );

void engineSetPayload ( void* payload );
void engineSetInput ( void (*)( int key, struct Payload* ));
void engineSetUpdate ( void (*)( struct Payload* ));
void engineSetDraw ( void (*)( struct Payload* ));
void engineSetResize ( void (*handler)( struct Payload* ) );
void engineSetTerminate ( void (*)( struct Payload* ) );

void engineLoadScene( const struct Scene* );


#endif /* CRAWL_ENGINE_CORE_H */
