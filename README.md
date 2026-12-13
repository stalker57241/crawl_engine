# crawlengine

`en` [`ru`](README.ru.md)

A lightweight C game engine for building terminal-based games (roguelikes / dungeon crawlers) powered by `ncurses` and a custom **ECS (Entity Component System)** architecture.

## Project Architecture

The engine is organized into modular libraries built via CMake:

*   **`core`** (`include/core/`, `src/core/`) — main game loop, scene management (`struct Scene`), input polling, and application lifecycle hooks.
*   **`ecs`** (`include/ecs/`, `src/ecs/`) — entity, component, and store (`store_t`) management, stage-based system scheduling (`stageidx`), and component queries (`QUERY`).
*   **`render`** (`include/render/`, `src/render/`) — `ncurses` wrapper, frame timing control, cursor positioning, and a 2.5D camera (`x, y` coordinates with `z, depth` layer filtering).
*   **`ui`** (`include/ui/`, `src/ui/`) — nested window management (`derwin`) and dirty-tracked `ScreenBuffer` rendering with optional clipping (`SCREEN_BUFFER_CLIP`).
*   **`util`** (`include/util/`, `src/util/`) — utility primitives including signature-checked memory buffers, a stack container, a file logger, and common macros (`MIN`, `MAX`, `CLAMP`).

## Dependencies

*   C compiler (GCC / Clang)
*   **CMake** 3.10 or higher
*   **ncurses** development library (`libncurses-dev` / `ncurses-devel`)

## Building

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

This builds the static libraries `libcrawlengine.a`, `libecs.a`, `librender.a`, `libui.a`, and `libutil.a`.

### Installation

```bash
mkdir build
cmake -B build
cmake --build build
sudo cmake --install build
```

Now `crawlengine` can be easily added to project using `find_package` and `target_link_libraries`

## Quick Start

The engine handles terminal initialization, the main loop, and resource cleanup automatically. When linking against the `crawlengine` target, the standard `main` entry point is remapped to `preinit`.

### Minimal Example

```c
// resolved from include/crawlengine/core
#include "common.h" 
#include "input.h"

void on_input(int key, struct Payload* payload) {
    if (key == CRAWL_KEY_ESC || key == 'q') {
        engineSetShouldPlay(false);
    }
}

void on_draw(struct Payload* payload) {
    // Render frame
}

int main(int argc, const char* const argv[]) {
    static struct Scene main_scene = {
        .input = on_input,
        .draw = on_draw,
    };

    engineLoadScene(&main_scene);
    return 0;
}
```

### Integrating via CMake

```cmake
# ...
add_subdirectory(crawlengine)

add_executable(${PROJECT_NAME} main.c)
target_link_libraries(${PROJECT_NAME} PRIVATE crawlengine)
```

If you [installed](#installation) it:

```cmake
# ...
find_package(crawlengine REQUIRED)

add_executable(${PROJECT_NAME} main.c)
target_link_libraries(${PROJECT_NAME} PRIVATE crawlengine::crawlengine)
```

## Running & Logging

By default, the engine writes runtime logs to `crawl.log`. You can specify a custom log file path using the `--log` CLI flag:

```bash
build/game --log game_debug.log
```

# Credits

Text above generated with `AI`. Not this line. Also Not installation section. Not engine itself too, I written it myself.
