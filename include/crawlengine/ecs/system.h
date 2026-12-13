#ifndef CRAWL_ENGINE_ECS_SYSTEM_H
#define CRAWL_ENGINE_ECS_SYSTEM_H

#include "crawlengine/ecs/ref.h"

typedef void (*system_fn)(ref_t entity, void** components, void* payload);

struct System {
	component_t* req;
	int stageidx;
	component_t count;
	system_fn fn;
};

void ecsSystemInit(void);
void ecsSystemShutdown(void);

int systemRegister(struct System update, void* payload);
void systemsUpdate(int stageidx, store_t store);

#endif /* CRAWL_ENGINE_ECS_SYSTEM_H */