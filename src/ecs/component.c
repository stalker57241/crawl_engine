#include <stddef.h>
#include "ecs/component.h"
#include <stdlib.h>


struct ComponentNode {
	struct ComponentNode* next;
	size_t size;
	void (*create)( void* mem, void* payload);
	void (*destroy)( void* component, void* payload);
};

static struct ComponentList {
	unsigned long count;
	struct ComponentNode* root;
} components = { 0 };


static void componentsUnset ( void ) {
	components.root = NULL;
	components.count = 0;
}

void ecsComponentInit ( void ) {
	componentsUnset();
}
void ecsComponentShutdown ( void ) {
	struct ComponentNode* node = components.root;
	while (node) {
		struct ComponentNode* next = node->next;
		free(node);
		node = next;
	}
	componentsUnset();
}


static struct ComponentNode* findComponent ( component_t component ) {
	if (component == 0 || component > components.count) return NULL;
	component_t index = components.count;
	for (struct ComponentNode* node = components.root; node; node = node->next) {
		if (index == component) {
			return node;
		}
		index--;
	}
	return NULL;
}

component_t componentRegister(struct ComponentMeta* meta) {
	struct ComponentNode* node = malloc(sizeof(struct ComponentNode));
	if (!node) return 0;
	node->size = meta->size;
	node->create = meta->create;
	node->destroy = meta->destroy;
	node->next = components.root;
	components.root = node;
	return ++components.count;
}

void componentsClear( void ) {
	for ( struct ComponentNode* node = components.root; node; ) {
		struct ComponentNode* current = node;
		node = node->next;
		free(current);
	}
}
int componentCreate(component_t component, void** pcomponent, void* payload) {
	struct ComponentNode* node = findComponent(component);
	if (!node || (!pcomponent && !node->create)) return -1;
	void* ptr = calloc(1, node->size);
	if (!ptr) return -1;
	if (node->create) node->create(ptr, payload);
	if (pcomponent) *pcomponent = ptr;
	return 0;
}


int componentDestroy(component_t component, void* pcomponent, void* payload) {
	struct ComponentNode* node = findComponent(component);
	if (!node || !pcomponent) return -1;
	if (node->destroy) node->destroy(pcomponent, payload);
	free( pcomponent );
	return 0;
}
