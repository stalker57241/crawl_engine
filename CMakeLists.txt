cmake_minimum_required(VERSION 3.10)

project(crawlengine LANGUAGES C)

add_library(util
	src/util/buffer.c
	src/util/stack.c
	src/util/logger.c
)
target_include_directories(util PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)

add_library(ui src/ui/common.c
	src/ui/screenbuffer.c)
target_link_libraries(ui PRIVATE util render)
add_library(${PROJECT_NAME}::ui ALIAS ui)


add_library(render src/render/common.c
	src/render/camera.c)
target_link_libraries(render ncurses util)
add_library(${PROJECT_NAME}::render ALIAS render)


add_library(ecs src/ecs/component.c
	src/ecs/entitystore.c
	src/ecs/system.c
	src/ecs/common.c)
target_link_libraries(ecs util)
add_library(${PROJECT_NAME}::ecs ALIAS ecs)


add_library(${PROJECT_NAME} src/core/common.c)

target_link_libraries(${PROJECT_NAME}
	PUBLIC ${PROJECT_NAME}::ui
	PUBLIC ${PROJECT_NAME}::render
	PUBLIC ${PROJECT_NAME}::ecs
	PUBLIC util)
target_include_directories(${PROJECT_NAME}
	INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/core>
	PUBLIC $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)
	
target_compile_definitions(render PRIVATE ENGINE)
target_compile_definitions(ui PRIVATE ENGINE)
target_compile_definitions(${PROJECT_NAME} INTERFACE main=preinit PRIVATE COMPONENT_INDEX_MAX=1024)
