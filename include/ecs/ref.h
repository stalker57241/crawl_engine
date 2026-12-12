#ifndef CRAWL_ENGINE_ECS_REF_H
#define CRAWL_ENGINE_ECS_REF_H


typedef unsigned long component_t;
typedef unsigned long entity_t;
typedef unsigned long store_t;

typedef struct {
	component_t component;
	entity_t entity;
	store_t store;
} ref_t;

#define NULL_REF (( ref_t ) { 0, 0, 0 })
#define REF_IS_NULL(ref) ( ref.component == 0 && ref.entity == 0 && ref.store == 0)

#endif /* CRAWL_ENGINE_ECS_REF_H */
