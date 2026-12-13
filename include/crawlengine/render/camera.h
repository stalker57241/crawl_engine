#ifndef CRAWL_ENGINE_CAMERA_H
#define CRAWL_ENGINE_CAMERA_H


#include <stdbool.h>

struct Camera {
    long x, y;
    unsigned char z, depth;
};
int cameraSetup(struct Camera* cam,
    unsigned int depth
);
int cameraMove(struct Camera* cam,
    long x, long y, unsigned char z
);
int cameraCenterAt(struct Camera* cam,
    long x, long y, unsigned char z,
    short screenwidth, short screenheight
);

bool cameraContains(struct Camera* cam,
    long x, long y, unsigned char z,
    short screenwidth, short screenheight
);

static inline void cameraWorldToScreen(
    const struct Camera* cam,
    long wx, long wy,
    int* sx, int* sy
) {
    *sx = (int)(wx - cam->x);
    *sy = (int)(wy - cam->y);
}

#endif /* CRAWL_ENGINE_CAMERA_H */