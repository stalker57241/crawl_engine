#include "util/buffer.h"
#include "util/logger.h"

#include "ui/common.h"
#include "ui/screenbuffer.h"
#include <stdlib.h>
#include <string.h>
#include <ncurses.h>

#include "ui.h"

struct WindowNode* findWindow(cwindow_t index);

struct ScreenBuffer* spawnScreenBuffer( cwindow_t window, struct Point size, struct Point position, int flags) {
	struct ScreenBuffer* buffer = malloc(sizeof(struct ScreenBuffer));
	if (!buffer) return NULL;
	buffer->buffer = spawnBuffer(size.x * size.y, sizeof(char));
	if (!buffer->buffer) {
		free(buffer);
		return NULL;
	}
	buffer->window = window;
	buffer->size = size;
	buffer->position = position;
	buffer->flags = (flags & ~(SCREEN_BUFFER_INTERNAL_FLAGS)) | SCREEN_BUFFER_INTERNAL_DIRTY;
	sbClear( buffer );

	elog("[SCREEN_BUFFER] ::spawnScreenBuffer successful\n");
	return buffer;
}
void sbClear ( struct ScreenBuffer* sb) {
	bufferClear(sb->buffer, sizeof(char), sb->size.x * sb->size.y, ' ');
}

void dropScreenBuffer ( struct ScreenBuffer* buffer ) {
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
	int length = strlen(line);
	for (int i = 0; i < length; i++) {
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