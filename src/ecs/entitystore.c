#include <stdlib.h>

#include "crawlengine/util/util.h"

#include "crawlengine/ecs/entitystore.h"
#include "crawlengine/ecs/component.h"
#include "crawlengine/ecs/ref.h"
#include "crawlengine/ecs/query.h"

#define COMPONENT_CAPACITY_STEP 32
#define ENTITY_CAPACITY_STEP 256

struct Entity {
	component_t component_count;
	component_t component_capacity;
	void** components;
};

struct Store {
	struct Store* next;
	entity_t count;
	entity_t capacity;
	struct Entity** entities;
};

static struct Stores {
	store_t count;
	struct Store* root;
} stores = { 0, NULL };

static struct Store* getStore ( store_t index ) {
	if (index == NULL_STORE || index > stores.count) return NULL;
	
	int i = stores.count;
	for (struct Store* node = stores.root; node; node = node->next) {
		if (i == index) return node;
		i--;
	}
	return NULL;
}
static struct Entity* getEntity ( store_t store, entity_t entity ) {
	if (entity == NULL_ENTITY) return NULL;

	struct Store* storenode = getStore(store);
	if (!storenode || entity > storenode->count) return NULL;

	return storenode->entities[entity - 1];
}
static void* getComponent ( ref_t refcomponent ) {
	if (refcomponent.component == NULL_COMPONENT) return NULL;

	struct Entity* entity = getEntity(refcomponent.store, refcomponent.entity);

	if (!entity) return NULL;
	if (refcomponent.component > entity->component_count) return NULL;

	return entity->components[refcomponent.component - 1];
}
static entity_t findFreeEntity ( struct Store* store ) {
	if (!store) return 0;

	for (entity_t i = 0; i < store->count; i++) {
		if (store->entities[i] == NULL) return i + 1;
	}
	return 0;
}

void ecsEntityInit ( void ) {
	stores = (struct Stores) {
		.count = NULL_STORE,
		.root = NULL
	};
}
static void storeDestroy ( struct Store* store ) {
	if (!store) return;
	
	for (entity_t idx = 0; idx < store->count; idx++) {
		struct Entity* entity = store->entities[idx];
		if (!entity) continue;
		for (component_t c = 0; c < entity->component_count; c++) {
			if (entity->components[c] != NULL) componentDestroy(
				c + 1,
				entity->components[c],
				NULL
			);
			
		}
		free(entity->components);
		free(entity);
	}
	free(store->entities);
	free(store);
}
void ecsEntityShutdown ( void ) {
	int i = 0;
	for (struct Store* store = stores.root; store && i < stores.count; i++) {
		struct Store* next = store->next;
		storeDestroy(store);
		store = next;
	}
	stores.root = NULL;
	stores.count = NULL_STORE;
}
store_t storeInit ( void ) {
	struct Store* store = calloc(1, sizeof(struct Store));
	if( !store ) return NULL_STORE;
	store->capacity = ENTITY_CAPACITY_STEP;
	store->entities = calloc(store->capacity, sizeof(struct Entity*));
	if (!store->entities) {
		free(store);
		return NULL_STORE;
	}
	store->next = stores.root;
	stores.root = store;
	return ++stores.count;
}

ref_t spawnEntity ( store_t storeid ) {
	struct Store* store = getStore(storeid);
	if (!store) return NULL_REF;

	struct Entity* entity = malloc(sizeof(struct Entity));
	if (!entity) return NULL_REF;
	
	entity->component_count = 0;
	entity->component_capacity = COMPONENT_CAPACITY_STEP;
	entity->components = calloc(entity->component_capacity, sizeof(void*));
	
	if (!entity->components){
		free(entity);
		return NULL_REF;
	}
	
	entity_t entid = findFreeEntity(store);
	if (entid != 0) {
		store->entities[entid - 1] = entity;
		return (ref_t) {
			.component = NULL_COMPONENT,
			.entity = entid,
			.store = storeid
		};
	}

	if (store->count >= store->capacity) {
		entity_t newcap = store->capacity + ENTITY_CAPACITY_STEP;
		struct Entity** newarr = realloc(store->entities, sizeof(struct Entity*) * newcap);
		if (!newarr) {
			free(entity->components);
			free(entity);
			return NULL_REF;
		}
		store->entities = newarr;
		store->capacity = newcap;
	}
	store->entities[store->count] = entity;
	return (ref_t) {
		.component = NULL_COMPONENT,
		.entity = ++store->count,
		.store = storeid
	};
}
void destroyEntity ( ref_t refentity ) {
	if (REF_IS_NULL(refentity) || refentity.entity == NULL_ENTITY) return;
	struct Store* store = getStore(refentity.store);
	if (!store || refentity.entity > store->count) return;

	struct Entity* entity = store->entities[refentity.entity - 1];
	if (!entity) return; // Already destroyed

	// cleaning components
	for (component_t i = 0; i < entity->component_count; i++) {
		if (entity->components[i] != NULL) componentDestroy(
			i + 1,
			entity->components[i],
			NULL
		);
	}
	// freeing memory
	free(entity->components);
	free(entity);

	// resetting pointer
	store->entities[refentity.entity - 1] = NULL;
}

int entityComponentAdd (ref_t entity, ref_t* refcomponent, component_t component, void* payload, bool override ) {
	if (component == NULL_COMPONENT) return -1;

	struct Entity* node = getEntity(entity.store, entity.entity);
	if (!node) return -1;

	if (component >= node->component_capacity) {
		component_t oldcap = node->component_capacity;

		int steps = (component - 1) / COMPONENT_CAPACITY_STEP + 1;
		component_t newcap = steps * COMPONENT_CAPACITY_STEP;

		void** newarr = realloc(node->components, newcap * sizeof(void*));
		if (!newarr) return -1;

		for (component_t i = oldcap; i < newcap; i++)
			newarr[i] = NULL;

		node->component_capacity = newcap;
		node->components = newarr;
	}

	if (node->components[component - 1] != NULL) {
		if (override) {
			componentDestroy(component, node->components[component - 1], payload);
		} else {
			return -1; // Already created
		}
	}
	if (componentCreate(component, &node->components[component - 1], payload) != 0) return -1;
	if (component > node->component_count) node->component_count = component;

	if (refcomponent) {
		*refcomponent = (ref_t) {
			.store = entity.store,
			.entity = entity.entity,
			.component = component,
		};
	}
	return 0;
}

int entityComponentRemove (ref_t refcomponent ) {
	if (REF_IS_NULL(refcomponent) || refcomponent.component == NULL_COMPONENT) return -1;

	struct Entity* entity = getEntity(refcomponent.store, refcomponent.entity);
	if (!entity || refcomponent.component > entity->component_count) return -1;
	
	void* component = entity->components[refcomponent.component - 1];
	if (!component) return -1;

	if (componentDestroy(refcomponent.component, component, NULL) != 0) return -1;

	entity->components[refcomponent.component - 1] = NULL;
	return 0;
}

int entityComponentGet (ref_t refcomponent, void** pcomponent ) {
	void* component = getComponent(refcomponent);
	if (!component) return -1;

	if (pcomponent) *pcomponent = component;

	return 0;
}

struct Query queryCreate ( store_t store, component_t count, const component_t* components) {
	struct Query q = {
		.store = store,
		.current_index = 0,
		.count = CLAMP(count, 0, QUERY_MAX_COMPONENTS),
	};
	if (components) {
		for (component_t i = 0; i < q.count; i++) {
			q.components[i] = components[i];
		}
	} else {
		q.count = 0;
	}
	return q;
}

bool queryNext(struct Query* q, ref_t* outentity, void** components) {
	if (!q) return false;
	struct Store* store = getStore(q->store);
	if (!store) return false;

	while (q->current_index < store->count) {
		entity_t idx = q->current_index++;
		struct Entity* entity = store->entities[idx];
		if(!entity) continue;

		bool match = true;
		for (component_t c = 0; c < q->count; c++) {
			component_t compid = q->components[c];
			if (compid == NULL_COMPONENT ||
				compid > entity->component_count ||
				entity->components[compid - 1] == NULL
			) {
				match = false;
				break;
			}
			if (components) {
				components[c] = entity->components[compid - 1];
			}
		}
		if (match) {
			if (outentity) {
				outentity->store = q->store;
				outentity->entity = idx + 1;
				outentity->component = NULL_COMPONENT;
			}
			return true;
		}
	}
	return false;
}

void queryResetCursor(struct Query* q) {
	q->current_index = 0;
}