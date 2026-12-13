#include <stdlib.h>
#include <string.h>

#include "crawlengine/util/stack.h"


struct Stack* spawnStack( size_t elemsz, void (*ondestroyelemcb)(void* payload) ) {
	struct Stack* stack = malloc(sizeof(struct Stack));
	if (!stack) return NULL;
	stack->count = 0;
	stack->size = elemsz;
	stack->root = NULL;
	stack->ondestroyelemcb = ondestroyelemcb;
	return stack;
}
void dropStack( struct Stack* stack ) {
	for ( struct StackNode* node = stack->root; node; ) {
		struct StackNode* current = node;
		node = node->next;
		if (stack->ondestroyelemcb) stack->ondestroyelemcb(current->payload);
		free(current->payload);
		free(current);
	}
	free(stack);
}

static struct StackNode* makeNode(size_t size) {
	struct StackNode* node = malloc(sizeof(struct StackNode));
	if (!node) return NULL;
	node->payload = malloc(size);
	if (!node->payload) {
		free(node);
		return NULL;
	}
	node->next = NULL;
	return node;
}

static struct StackNode* getNode(struct Stack* stack, size_t idx) {
	if (stack->count < idx) return NULL;
	struct StackNode* node = stack->root;
	for (size_t i = 0; i < idx && node; i++) {
		node = node->next;
	}
	return node;
}
static struct StackNode* getFreeNode(struct Stack* stack) {
	for (struct StackNode* node = stack->root; node; node = node->next) {
		if (node->payload == NULL) return node;
	}
	return NULL;
}

size_t stackPush (struct Stack* stack, void* payload) {
	if (!stack) return -1;
	if (!payload) return -1;
	struct StackNode* new = getFreeNode(stack);
	if (!new) new = makeNode(stack->size);
	if (!new) return -1;
	memcpy(new->payload, payload, stack->size);
	new->next = stack->root;
	stack->root = new;
	size_t count = stack->count;
	stack->count++;
	return count;
}
void stackFree (struct Stack* stack, size_t index) {
	struct StackNode* node = getNode(stack, index);
	if (!node) return;
	free(node->payload);
	node->payload = NULL;
}