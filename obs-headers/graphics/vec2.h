/*
 * Minimal vec2 header for plugin compilation
 */

#ifndef GS_VEC2_H
#define GS_VEC2_H

struct vec2 {
    float x, y;
};

static inline void vec2_set(struct vec2 *dst, float x, float y)
{
    dst->x = x;
    dst->y = y;
}

static inline void vec2_zero(struct vec2 *dst)
{
    dst->x = 0.0f;
    dst->y = 0.0f;
}

#endif