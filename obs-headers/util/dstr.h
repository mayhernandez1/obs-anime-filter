/*
 * Minimal dstr header for plugin compilation
 */

#ifndef UTIL_DSTR_H
#define UTIL_DSTR_H

#include <stddef.h>
#include <stdarg.h>

struct dstr {
    char *array;
    size_t len;
    size_t capacity;
};

static inline void dstr_init(struct dstr *dst)
{
    dst->array = NULL;
    dst->len = 0;
    dst->capacity = 0;
}

static inline void dstr_free(struct dstr *dst)
{
    if (dst->array) {
        free(dst->array);
        dst->array = NULL;
    }
    dst->len = 0;
    dst->capacity = 0;
}

static inline void dstr_copy(struct dstr *dst, const char *src)
{
    if (!src) {
        dstr_free(dst);
        return;
    }
    size_t len = strlen(src);
    dst->array = realloc(dst->array, len + 1);
    memcpy(dst->array, src, len + 1);
    dst->len = len;
    dst->capacity = len + 1;
}

static inline void dstr_cat(struct dstr *dst, const char *src)
{
    if (!src) return;
    size_t len = strlen(src);
    dst->array = realloc(dst->array, dst->len + len + 1);
    memcpy(dst->array + dst->len, src, len + 1);
    dst->len += len;
    dst->capacity = dst->len + 1;
}

static inline void dstr_printf(struct dstr *dst, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    int len = vsnprintf(NULL, 0, format, args);
    va_end(args);
    if (len < 0) return;
    dst->array = realloc(dst->array, len + 1);
    va_start(args, format);
    vsnprintf(dst->array, len + 1, format, args);
    va_end(args);
    dst->len = len;
    dst->capacity = len + 1;
}

#endif