#include "crawlengine/render/camera.h"


int cameraSetup(struct Camera* cam, unsigned int depth) {
    if (!cam) return -1;
    cam->x = 0;
    cam->y = 0;
    cam->z = 0;

    cam->depth = depth;
    return 0;
}

int cameraMove(struct Camera* cam, long x, long y, unsigned char z) {
    if (!cam) return -1;
    cam->x = x;
    cam->y = y;
    cam->z = z;

    return 0;
}

int cameraCenterAt(struct Camera* cam, long x, long y, unsigned char z, short screenwidth, short screenheight) {
    if (!cam) return -1;
    cam->x = x - screenwidth / 2;
    cam->y = y - screenheight / 2;
    cam->z = z;
    return 0;
}

bool cameraContains(struct Camera* cam, long x, long y, unsigned char z, short screenwidth, short screenheight) {
    if (!cam || screenwidth <= 0 || screenheight <= 0) return false;
    if (x < cam->x || x >= cam->x + screenwidth) return false;
    if (y < cam->y || y >= cam->y + screenheight) return false;
    if (z > cam->z || (int)z < (int)cam->z - (int)cam->depth) return false;
    return true;
}