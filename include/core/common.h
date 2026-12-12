#ifndef CRAWL_ENGINE_CORE_H
#define CRAWL_ENGINE_CORE_H

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

#include "util/util.h"



struct Payload {
	unsigned short width, height;
	void *ptr;
	double delta;
};

struct Scene {
	void (*init)( struct Payload* );
	void (*update)( struct Payload* );
	void (*draw)( struct Payload* );
	void (*input)( int key, struct Payload* );
	void (*terminate)( struct Payload* );
	void* payload;	
};

int engineInit ( const char* logfile );
void engineTerminate ( void );

void engineSetShouldPlay( bool );

void engineSetPayload ( void* payload );
void engineSetInput ( void (*)( int key, struct Payload* ));
void engineSetUpdate ( void (*)( struct Payload* ));
void engineSetDraw ( void (*)( struct Payload* ));
void engineSetTerminate ( void (*)( struct Payload* ) );

void engineLoadScene( const struct Scene* );


#endif /* CRAWL_ENGINE_CORE_H */
