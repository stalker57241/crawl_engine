#include <stdbool.h>
#include <string.h>
#include <stdlib.h>

#include "util/buffer.h"

#define SIGTYPE unsigned short
#define SIGSIZE sizeof(SIGTYPE)

static const SIGTYPE signature = 0x00BF;

#define INDEX(buffer) (((char*) buffer) + SIGSIZE)

void* spawnBuffer(size_t length, size_t element_size) {
	if (length == 0 || element_size == 0) return NULL;
	void* buffer = malloc(SIGSIZE + length * element_size);
	if (!buffer) return NULL;
	*(SIGTYPE*) buffer = signature;
	bufferClear(buffer, element_size, length, 0);

	return buffer;
}
void dropBuffer(void* buffer) {
	if (!isBuffer(buffer)) return;
	*(SIGTYPE*) buffer = 0;
	free(buffer);
}

void bufferClear(void* buffer, size_t elemsize, size_t length, int def) {
	if (!buffer || !isBuffer(buffer)) return;
	memset(INDEX(buffer), def, length * elemsize);
}

bool isBuffer(void* buffer) {
	if (!buffer) return false;
	return (*(SIGTYPE*) buffer) == signature;
}
void bufferSetValue(void* buffer, size_t elemsize, size_t offset, const void* value) {
	if (!isBuffer(buffer)) return;
	memcpy(INDEX(buffer) + offset * elemsize, value, elemsize);
}
int bufferGetValue(void* buffer, size_t elemsize, size_t offset, void* pvalue) {
	if (!isBuffer(buffer)) return -1;
	memcpy(pvalue, INDEX(buffer) + offset * elemsize, elemsize);
	return 0;
}
