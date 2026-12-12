#include "ecs/entitystore.h"
#include "ecs/component.h"
#include "ecs/system.h"
#include "ecs/common.h"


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