#ifndef CRAWL_ENGINE_UI_H
#define CRAWL_ENGINE_UI_H


struct Point {
	unsigned int x, y;
};

typedef unsigned long cwindow_t;


#define ROOT_WINDOW ((cwindow_t) 0)

int uiInit ( void );
void uiTerminate ( void );
void uiClearWindows( void );

int uiNewWindow ( cwindow_t* out, cwindow_t parent, int w, int h, int ox, int oy );
void uiWindowResize ( cwindow_t window, int w, int h, int ox, int oy );

void uiRefresh ( cwindow_t window );
#endif /* CRAWL_ENGINE_UI_H */
