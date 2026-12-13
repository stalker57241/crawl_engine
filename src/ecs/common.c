#include "crawlengine/ecs/entitystore.h"
#include "crawlengine/ecs/component.h"
#include "crawlengine/ecs/system.h"
#include "crawlengine/ecs/common.h"


void ecsInit( void ) {
	ecsComponentInit();
	ecsEntityInit();
	ecsSystemInit();
}
void ecsShutdown ( void ) {
	ecsSystemShutdown();
	ecsEntityShutdown();
	ecsComponentShutdown();
}