#ifndef ENGINE_CORE_BUFFER_H
#define ENGINE_CORE_BUFFER_H

#define __need_size_t
#include <stddef.h>
#include <stdbool.h>

void* spawnBuffer(size_t length, size_t element_size);
void dropBuffer(void* buffer);
void bufferClear(void* buffer, size_t elemsize, size_t length, int def);

bool isBuffer(void* buffer);
void bufferSetValue(void* buffer, size_t elemsize, size_t offset, const void* value);
int bufferGetValue(void* buffer, size_t elemsize, size_t offset, void* pvalue);

#endif /* ENGINE_CORE_BUFFER_H */
