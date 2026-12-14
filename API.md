# `crawlengine` API

API-documentation for [`crawlengine`](README.md).

**Components**:

- [core](#Core)
- [ui](#UI)
- [render](#Render)
- [util](#Util)
- [ECS](#ECS)

**Pipeline**:

- `engineInit`
  1. `loggerInit`
  2. `renderInit`
  3. `uiInit`
  4. `ecsInit`
- `preinit`(`main`)
  For selecting initial scene, configuring engine, and setting up global used-defined resources
  - Set up `delay`
- Loop
  1. If *next scene* loaded:
      1. `scene::terminate` (of old scene)
      2. Load scene
      3. reset *next scene*
  2. `scene::resize` | `scene::input`
  3. `scene::update`
  4. Clear the screen
  5. `state::draw`
  6. Redraw whole screen
  7. Wait for `delay`
- `scene::terminate`
- `engineTerminate`
  1. `ecsShutdown`
  2. `uiTerminate`
  3. `renderTerminate`
  4. `loggerTerminate`
- Return status of `preinit` (`main`) call

# Scene lifecycle 

## `init`

Called once, when scene fully loaded.

## `terminate`

Called once, when scene unloaded.

## `input`

Called when got some processable input.

## `update`

Called between input processing and drawing.

## `draw`

Called every frame to draw

## `payload`

Pointer to user-defined structure. [More](#Core)

# Components

## Core

### Lifecycle

There are several methods and structures, that allows you to control scenes:

```C
void engineLoadScene ( struct Scene* );
/* vvv */
struct Scene {
  void* payload; // For passing your own data (to field ptr) to payload
  void (*init)(struct Payload* payload); // Start function of your scene
  void (*terminate)(struct Payload* payload); // clean function of your scene. Called between scene change, and after game end.
  void (*update)(struct Payload* payload); // Free place for your game logic step. `delta` soon
  void (*draw)(struct Payload* payload);  // There you will draw scene
  void (*input)(int key, struct Payload* payload); // Preprocessed input for you. #include "crawlengine/core/input.h" for CONSTS.
  void (*redraw)(struct Payload* payload); // Called we terminal resized. Look accurate at uiResizeWindow(); 
};
/* vvv */
struct Payload {
  /* Useful information */
  unsigned short width, height; /* Actual size of terminal */
  // More metas will come soon
  // ...
  /* Your data */
  void* ptr;
};
```

Also here are stop button of whole engine:

```C
engineSetShouldPlay(bool);

/* Lifecycle example */


engineSetShouldPlay(false);
/* vvv */
/* Game loop finished */
/* vvv */
scene::terminate();
/* vvv */
engineTerminate()
/* vvv */
return status; // Now status still 0
```

Set it to `false`, to stop engine. May be unset on later stages of loop.

## UI
(User Interface)

### Lifecycle

Allows you to create windows.

```C
int uiNewWindow ( cwindow_t* out, cwindow_t parent, int w, int h, int ox, int oy );
// Sets out to window index
// parent can be from 0 to unsigned long int maximum. When it zero, parent of window is root window.
// returns 0, when OK, else -1.
```

**Termination**:

When scene ended, you'll need to clear after yourself:

```C
uiClearWindows ( void );
```

It destroys every window, and recaptures root window.

**Root Window**

Zeroth window. Undeletable. Basement for others window

**Resizing**

In event of terminal resize there can be useful function:
```c
void uiWindowResize ( cwindow_t window, int w, int h, int ox, int oy );
```

Use `uiRefresh ( cwindow_t window );` When you need to draw contents of window to terminal.

### ScreenBuffers

**Header**:
```c
#include "crawlengine/ui/screenbuffer.h"
```
Core of rendering system.

#### Lifecycle:
```c
/* begin */
struct ScreenBuffer* spawnScreenBuffer( cwindow_t window, struct Point size, int flags );
/* end */
void dropScreenBuffer( struct ScreenBuffer* buffer );
/* step */
void sbClear ( struct ScreenBuffer* sb);
```
#### Window interaction
```c
void sbSwap(struct ScreenBuffer* buffer);
```
#### Drawing
```c
void sbPutCharAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, char c);
void sbPutLineAt(struct ScreenBuffer* buffer, unsigned int x, unsigned int y, const char* line);
```

#### Configuration
```c
/* Enable or disable clipping */
void sbSetClip( struct ScreenBuffer* buffer, bool value );
```
## ECS
(Entity Component System)
**Headers**:
```c
#include "crawlengine/ecs/common.h"
#include "crawlengine/ecs/ref.h"
#include "crawlengine/ecs/entitystore.h"
#include "crawlengine/ecs/system.h"
#include "crawlengine/ecs/component.h"
```

### Entity

**Definition**:
```c
typedef unsigned long entity_t;
```

Index of some entity in your entitystore

### Store

**Definition**:
```c
typedef unsigned long store_t
```

Index of your storage.

**Note**: *Do not spam it if you want it to work fast*

### Component

**Definition**:
```c
typedef unsigned long component_t;
```

Index of some component in component register. Optimisation in progress.

### Reference

**Definition**:
```c
typedef struct {
	component_t component;
	entity_t entity;
	store_t store;
} ref_t;
```
Route right to your entity/component.

### System

```c
int systemRegister(struct System update, void* payload);
struct System {
	component_t* req;
	int stageidx;
	component_t count;
	system_fn fn;
};
typedef void (*system_fn)(ref_t entity, void** components, void* payload);
```

To register your system, call `systemRegister(...)`. Every system stores it's own environment, `payload`.

`struct System` contains array of required components, it's length, index of stage (User-defined too), when call, and callback `fn`.

Register passes `struct System` data right in container.

`void** components` is analog of archetype. Indexes of mentioned in `req` components references to `components`.

*Example*:
```c
enum {
  STAGE_RENDER,
};
struct RenderState {
  struct ScreenBuffer* buffer;
} rstate = {};
static void renderSystem(ref_t entity, void** components, void* payload);
struct System render_sys = {
  .req = (component_t[]) { /* 0 */ position, /* 1 */ renderable },
  .count = 2,
  .stageidx = STAGE_RENDER,
  .fn = renderSystem,
};
/* ... */

  systemRegister(render_sys, &rstate);

/* ... */
void renderSystem(ref_t entity, void** components, void* payload) {
  (void) entity; // Cancelling entity, optional
  struct RenderState* rs = (struct RenderState*) payload;
  if (!rs) return; // No sb
  struct Position* position = components[0]; // Components are changeable, use it, while no archetypes
  struct RenderObject* robj = components[1];
  int x = position->x;
  int y = position->y;
  char glyph = robj.glyph;

  sbPutCharAt(rs->buffer, x, y, glyph);
}
```

**systemsUpdate**:
```c
void systemsUpdate(int stageidx, store_t store);
```

Calls every system on specified `store`, that works on `stageidx`

### Archetype

**WIP**: *Coming soon...*

## Render

Allows you to draw diretly to ROOT window, ignoring `screen buffer`.

```c
void renderGetSize ( unsigned short * pw, unsigned short * ph );
// puts to pw, ph size of screen
void renderCursor ( unsigned short x, unsigned short y );
// moves cursor to point { x, y }
void renderPoint ( unsigned short x, unsigned short y, char c );
// draws char c at point { x .y }
void renderClear ( void );
// clears render. Internal
void renderRefresh ( void );
// refreshes root window. Internal
void renderRedraw( void );
// redraws window. Internal
void renderUpdateInterval(unsigned int ms);
// control napping of engine at end of cycle
```

### Camera
```c
struct Camera {
    long x, y;
    unsigned char z, depth;
};
```

Configures `struct Camera`.

Everything counts from top-left-upper corner.

## Util
(Utilitary elements)
### `util.h`
QoL macros, used in engine, and can be used by you.
```c
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, a, b) MIN(MAX((x), (a)), (b))
#define SIZEARR(arr) (sizeof(arr) / sizeof(arr[0]))
```
### Stack
```c
struct StackNode {
	void* payload;
	struct StackNode* next;
};

struct Stack {
	struct StackNode* root;
	size_t count;
	size_t size;
	void (*ondestroyelemcb)(void* payload);
};
```
**WIP** stack universal implementation.

**Methods**:
```c
/* Lifecycle */
struct Stack* spawnStack( size_t elemsz, void (*ondestroyelemcb)(void* payload) );
void dropStack( struct Stack* );
/* Actions */
size_t stackPush (struct Stack* stack, void* payload);
void stackFree (struct Stack* stack, size_t index);
```

### Buffer

Raw buffer implementation. Basement for `ScreenBuffer`. Allows to write any data with constant `element_size`. Non-changeable length.

```c
typedef void* Buffer;

Buffer spawnBuffer(size_t length, size_t element_size);
void dropBuffer(Buffer buffer);
void bufferClear(Buffer buffer, size_t elemsize, size_t length, unsigned char def);

void bufferSetValue(Buffer buffer, size_t elemsize, size_t offset, const void* value);
int bufferGetValue(Buffer buffer, size_t elemsize, size_t offset, void* pvalue);
```
