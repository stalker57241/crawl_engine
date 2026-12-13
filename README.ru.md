# crawlengine

[`en`](README.md) `ru`

Лёгкий игровой движок на языке C для создания терминальных игр (roguelike / dungeon crawler) на базе библиотеки `ncurses` с собственной архитектурой **ECS (Entity Component System)**.

## Архитектура проекта

Движок разбит на несколько независимых модулей, собираемых через CMake:

*   **`core`** (`include/core/`, `src/core/`) — главный игровой цикл, управление сценами (`struct Scene`), обработка ввода и жизненный цикл приложения.
*   **`ecs`** (`include/ecs/`, `src/ecs/`) — система сущностей, компонентов, хранилищ (`store_t`), систем с поддержкой стадий выполнения (`stageidx`) и выборок (`QUERY`).
*   **`render`** (`include/render/`, `src/render/`) — обёртка над `ncurses`, управление частотой обновления кадров, курсором и 2.5D-камерой (координаты `x, y` + глубина слоёв `z, depth`).
*   **`ui`** (`include/ui/`, `src/ui/`) — управление дочерними окнами (`derwin`) и буферизированный вывод текста через `ScreenBuffer` с поддержкой отсечения (`SCREEN_BUFFER_CLIP`).
*   **`util`** (`include/util/`, `src/util/`) — вспомогательные структуры: типизированные буферы с проверкой сигнатуры, стек, файловый логгер и базовые макросы (`MIN`, `MAX`, `CLAMP`).

## Зависимости

*   Компилятор C (GCC / Clang)
*   **CMake** версии 3.10 или выше
*   Библиотека **ncurses** (`libncurses-dev` / `ncurses-devel`)

## Сборка

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

В результате будут собраны статические библиотеки `libcrawlengine.a`, `libecs.a`, `librender.a`, `libui.a` и `libutil.a`.

### Установка

```bash
mkdir build
cmake -B build
cmake --build build
sudo cmake --install build
```

## Быстрый старт

Движок берёт на себя инициализацию терминала, главный цикл и освобождение ресурсов, переопределяя стандартную точку входа `main` на `preinit` при подключении цели `crawlengine`.

### Пример минимального приложения

```c
// подключается из include/crawlengine/core
#include "common.h"
#include "input.h"

void on_input(int key, struct Payload* payload) {
    if (key == CRAWL_KEY_ESC || key == 'q') {
        engineSetShouldPlay(false);
    }
}

void on_draw(struct Payload* payload) {
    // Отрисовка кадра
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

### Подключение в CMakeLists.txt вашего проекта

```cmake
add_subdirectory(crawlengine)

add_executable(my_game main.c)
target_link_libraries(my_game PRIVATE crawlengine)
```

Если использован `cmake --install`

```cmake
find_package(crawlengine REQUIRED)
add_executable(my_game main.c)
target_link_libraries(my_game PRIVATE crawlengine::crawlengine)
```

## Запуск и логирование

По умолчанию движок записывает системные логи в файл `crawl.log`. Вы можете указать собственный путь через аргумент командной строки `--log`:

```bash
./my_game --log game_debug.log
```

# Титры

Текст выше сгенерирован `ИИ`. Но не данная строчка. И не раздел [`Установка`](#Установка). И сам движок тоже - я писал его неделю.
