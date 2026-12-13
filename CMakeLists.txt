cmake_minimum_required(VERSION 3.10)

project(crawlengine
	VERSION 0.1.1
	LANGUAGES C
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

#
# UTIL
#

add_library(util
	src/util/buffer.c
	src/util/stack.c
	src/util/logger.c
)
target_include_directories(util PUBLIC
	$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
	$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
add_library(${PROJECT_NAME}::util ALIAS util)
set_target_properties(util PROPERTIES OUTPUT_NAME crawl_engine_util)
#
# UI
#

add_library(ui src/ui/common.c
	src/ui/screenbuffer.c)
target_link_libraries(ui PRIVATE util render)
add_library(${PROJECT_NAME}::ui ALIAS ui)
set_target_properties(ui PROPERTIES OUTPUT_NAME crawl_engine_ui)

#
# RENDER
#

add_library(render src/render/common.c
	src/render/camera.c)
target_link_libraries(render ncurses util)
add_library(${PROJECT_NAME}::render ALIAS render)
set_target_properties(render PROPERTIES OUTPUT_NAME crawl_engine_render)

#
# ECS
#

add_library(ecs src/ecs/component.c
	src/ecs/entitystore.c
	src/ecs/system.c
	src/ecs/common.c)
target_link_libraries(ecs util)
add_library(${PROJECT_NAME}::ecs ALIAS ecs)
set_target_properties(ecs PROPERTIES OUTPUT_NAME crawl_engine_ecs)

#
# crawlengine (CORE)
#

add_library(${PROJECT_NAME} src/core/common.c)

target_link_libraries(${PROJECT_NAME}
	PUBLIC ${PROJECT_NAME}::ui
	PUBLIC ${PROJECT_NAME}::render
	PUBLIC ${PROJECT_NAME}::ecs
	PUBLIC ${PROJECT_NAME}::util)
target_include_directories(${PROJECT_NAME}
	INTERFACE 
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/crawlengine/core>
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/crawlengine/core>
	PUBLIC 
		$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}/crawlengine>
		$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include/crawlengine>
)
	
target_compile_definitions(render PRIVATE ENGINE)
target_compile_definitions(ui PRIVATE ENGINE)
target_compile_definitions(ecs PRIVATE ENGINE)
target_compile_definitions(${PROJECT_NAME} INTERFACE main=preinit)

# INSTALLATION & EXPORT

set(CRAWLENGINE_INSTALL_CMAKEDIR "${CMAKE_INSTALL_LIBDIR}/cmake/${PROJECT_NAME}")

install(TARGETS ${PROJECT_NAME} ui render ecs util
	EXPORT ${PROJECT_NAME}Targets
	ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
	LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
	RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

install(DIRECTORY "${PROJECT_SOURCE_DIR}/include/"
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT ${PROJECT_NAME}Targets
	FILE ${PROJECT_NAME}Targets.cmake
	NAMESPACE ${PROJECT_NAME}::
	DESTINATION ${CRAWLENGINE_INSTALL_CMAKEDIR}
)

write_basic_package_version_file(
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
	VERSION ${PROJECT_VERSION}
	COMPATIBILITY SameMajorVersion
)

file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
	"include(\"\${CMAKE_CURRENT_LIST_DIR}/${PROJECT_NAME}Targets.cmake\")\n"
)

install(FILES
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}Config.cmake"
	"${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}ConfigVersion.cmake"
	DESTINATION ${CRAWLENGINE_INSTALL_CMAKEDIR}
)
