#ifndef CRAWL_ENGINE_SCREENBUFFER_H
#define CRAWL_ENGINE_SCREENBUFFER_H

#include "ui/common.h"
#include <stdbool.h>

#define INTERNAL_FLAGS_COUNT 1u
#define INTERNAL_FLAGS_OFFSET 24u

#define SCREEN_BUFFER_INTERNAL_FLAGS ((1u << INTERNAL_FLAGS_COUNT) - 1u) << INTERNAL_FLAGS_COUNT

typedef unsigned int bitfield_t;

enum SBMode {
	SCREEN_BUFFER_CLIP = 1u << 0u,
	
	/* Internal flags */
	SCREEN_BUFFER_INTERNAL_DIRTY = 1u << (INTERNAL_FLAGS_OFFSET + 0u),
};

struct ScreenBuffer {
	void* buffer;
	struct Point position, size;
	cwindow_t window;
	bitfield_t flags;
};

struct ScreenBuffer* spawnScreenBuffer( cwindow_t window, struct Point size, struct Point position, int flags );
void dropScreenBuffer( struct ScreenBuffer* buffer );

void sbSwap(struct ScreenBuffer* buffer);
bool sbIsNeedRedraw ( const struct ScreenBuffer* buffer );

void sbSetClip( struct ScreenBuffer* buffer, bool value );
void sbPutCharAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, char c);
void sbPutLineAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, const char* line);
void sbClear ( struct ScreenBuffer* sb);

#endif /* CRAWL_ENGINE_SCREENBUFFER_H */