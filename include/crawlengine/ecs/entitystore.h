#ifndef CRAWL_ENGINE_ENTITY_STORE_H
#define CRAWL_ENGINE_ENTITY_STORE_H

#include "crawlengine/ecs/ref.h"
#include <stdbool.h>


#define NULL_ENTITY ((entity_t) 0)
#define NULL_STORE ((store_t) 0)

void ecsEntityInit ( void );
void ecsEntityShutdown ( void );

ref_t spawnEntity ( store_t );
void destroyEntity ( ref_t );

int entityComponentAdd (ref_t refentity, ref_t* refcomponent, component_t, void*, bool );
int entityComponentRemove (ref_t refcomponent );
int entityComponentGet (ref_t refcomponent, void** pcomponent );

store_t storeInit ( void );

#endif /* CRAWL_ENGINE_ENTITY_STORE_H */