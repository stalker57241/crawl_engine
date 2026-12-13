#ifndef UTIL_H
#define UTIL_H

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define CLAMP(x, a, b) MIN(MAX((x), (a)), (b))
#define SIZEARR(arr) (sizeof(arr) / sizeof(arr[0]))

#endif /* UTIL_H */
