#ifndef CRAWL_ENGINE_COMPONENT_H
#define CRAWL_ENGINE_COMPONENT_H

#include <stddef.h>
#include "crawlengine/ecs/ref.h"

#define NULL_COMPONENT ((component_t) 0)

struct ComponentMeta {
	size_t size;
	void (*create)( void* mem, void* payload);
	void (*destroy)( void* component, void* payload);
};


void ecsComponentInit( void );
void ecsComponentShutdown( void );

component_t componentRegister(struct ComponentMeta* meta);
int componentCreate(component_t component, void** pcomponent, void* payload);
int componentDestroy(component_t component, void* pcomponent, void* payload);

#endif /* CRAWL_ENGINE_COMPONENT_H */