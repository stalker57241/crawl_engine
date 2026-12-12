#include "core/common.h"
#include "util/logger.h"

void input(int key, struct Payload* payload) {
    if (key == 'q') {
        engineSetShouldPlay(false);
    }
}

void resize(struct Payload* payload) {
    elog("Resized to: %dx%d\n", payload->width, payload->height);
}

static const struct Scene example = {
    .init = NULL,
    .resize = resize,
    .input = input,
    .draw = NULL,
    .update = NULL,
    .terminate = NULL,
};

int main(int argc, const char* const argv[]) {
    engineLoadScene(&example);
    return 0;
}