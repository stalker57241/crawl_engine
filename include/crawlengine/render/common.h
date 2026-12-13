#ifndef CRAWL_ENGINE_RENDER_H
#define CRAWL_ENGINE_RENDER_H

#include <ncurses.h>

int renderInit ( void );
void renderTerminate ( void );

void renderUpdateInterval ( unsigned int ms );
void renderGetSize ( unsigned short * pw, unsigned short * ph );
void renderCursor ( unsigned short x, unsigned short y );

void renderPoint ( unsigned short x, unsigned short y, char c );
void renderClear ( void );
void renderRefresh ( void );
void renderRedraw( void );

/* INTERNAL */
#ifdef ENGINE

WINDOW* root( void );

#endif /* ENGINE */
#endif /* CRAWL_ENGINE_RENDER_H */
