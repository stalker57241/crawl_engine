#include "crawlengine/util/buffer.h"
#include "crawlengine/util/logger.h"

#include "crawlengine/ui/common.h"
#include "crawlengine/ui/screenbuffer.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>

#include "ui.h"

struct WindowNode* findWindow(cwindow_t index);

struct ScreenBuffer* spawnScreenBuffer( cwindow_t window, struct Point size, int flags) {
	struct ScreenBuffer* buffer = malloc(sizeof(struct ScreenBuffer));
	if (!buffer) return NULL;
	buffer->buffer = spawnBuffer((size_t) size.x * (size_t) size.y, sizeof(char));
	if (!buffer->buffer) {
		free(buffer);
		return NULL;
	}
	buffer->window = window;
	buffer->size = size;
	buffer->flags = (flags & ~(SCREEN_BUFFER_INTERNAL_FLAGS)) | SCREEN_BUFFER_INTERNAL_DIRTY;
	sbClear( buffer );

	elog("[SCREEN_BUFFER] ::spawnScreenBuffer successful\n");
	return buffer;
}
void sbClear ( struct ScreenBuffer* sb) {
	bufferClear(sb->buffer, sizeof(char), (size_t) sb->size.x * (size_t) sb->size.y, ' ');
	sb->flags |= SCREEN_BUFFER_INTERNAL_DIRTY;
}

void dropScreenBuffer ( struct ScreenBuffer* buffer ) {
	if (!buffer) return;
	dropBuffer(buffer->buffer);
	free(buffer);
	elog("[SCREEN_BUFFER] ::dropScreenBuffer\n");
}
bool sbIsNeedRedraw ( const struct ScreenBuffer* buffer ) {
	return (buffer->flags & SCREEN_BUFFER_INTERNAL_DIRTY) != 0;
}

void sbSetClip(struct ScreenBuffer* buffer, bool value) {
	if (value) {
		buffer->flags |= SCREEN_BUFFER_CLIP;
	} else {
		buffer->flags &= ~SCREEN_BUFFER_CLIP;
	}
}

void sbPutCharAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, char c) {
	if (!buffer) return;
	unsigned int w = buffer->size.x;
	unsigned int h = buffer->size.y;
	if (w == 0 || h == 0) return;
	if (buffer->flags & SCREEN_BUFFER_CLIP) {
		if (x >= w || y >= h) return;
	} else {
		x %= w;
		y %= h;
	}
	size_t offset = (size_t) y * (size_t) w + (size_t) x;
	bufferSetValue(buffer->buffer, sizeof(char), offset, &c);
	buffer->flags |= SCREEN_BUFFER_INTERNAL_DIRTY;
}

void sbPutLineAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, const char* line) {
	size_t length = strlen(line);
	for (size_t i = 0; i < length; i++) {
		sbPutCharAt(buffer, x + i, y, line[i]);
	}
}
void sbSwap(struct ScreenBuffer* buffer) {
	if (!buffer) return;
	if (!(buffer->flags & SCREEN_BUFFER_INTERNAL_DIRTY)) return;
	struct WindowNode* node = findWindow(buffer->window);
	if (!node) return;
	WINDOW* window = node->window;

	char* line = calloc(buffer->size.x, sizeof(char));
	if (!line) return;
	for (unsigned int y = 0; y < buffer->size.y; y++) {
		if (bufferGetValue(buffer->buffer, sizeof(char) * buffer->size.x, y, line) == 0) {
			mvwaddnstr(window, y, 0, line, buffer->size.x);
		}
	}
	free(line);
	buffer->flags &= ~SCREEN_BUFFER_INTERNAL_DIRTY;
}