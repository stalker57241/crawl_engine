#ifndef ENGINE_CORE_STACK_H
#define ENGINE_CORE_STACK_H

#define __need_size_t
#include <stddef.h>

struct StackNode {
	void* payload;
	struct StackNode* next;
};

struct Stack {
	struct StackNode* root;
	size_t count;
	size_t size;
	void (*ondestroyelemcb)(void* payload);
};

struct Stack* spawnStack( size_t elemsz, void (*ondestroyelemcb)(void* payload) );
void dropStack( struct Stack* );
size_t stackPush (struct Stack* stack, void* payload);
void stackFree (struct Stack* stack, size_t index);

#endif /* ENGINE_CORE_STACK_H */