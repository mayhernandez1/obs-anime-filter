/*
 * Minimal OBS module header for plugin compilation
 * Based on obs-studio/libobs/obs-module.h
 */

#ifndef OBS_MODULE_H
#define OBS_MODULE_H

#include <stddef.h>
#include <stdint.h>

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

#define OBS_MODULE_VER_REQUIRED 1

typedef struct obs_module_t obs_module_t;

#define MODULE_VER_CURRENT 1
#define MODULE_VER_MINIMUM 1

#define OBS_MODULE_AUTHOR_MAX 256
#define OBS_MODULE_DESCRIPTION_MAX 1024
#define OBS_MODULE_BINARY_PATH_MAX 512

struct obs_module_info {
    const char *name;
    const char *description;
    const char *author;
    const char *version;
    const char *binary_path;
};

#define OBS_SOURCE_VIDEO 0x00000001
#define OBS_SOURCE_AUDIO 0x00000002
#define OBS_SOURCE_ASYNC_VIDEO 0x00000004
#define OBS_SOURCE_COMPOSITE 0x00000008
#define OBS_SOURCE_CUSTOM_DRAW 0x00000010
#define OBS_SOURCE_DO_NOT_DUPLICATE 0x00000020
#define OBS_SOURCE_DO_NOT_SELF_MONITOR 0x00000040

#define OBS_SOURCE_TYPE_INPUT 0
#define OBS_SOURCE_TYPE_FILTER 1
#define OBS_SOURCE_TYPE_TRANSITION 2
#define OBS_SOURCE_TYPE_SCENE 3

typedef struct obs_source_info {
    const char *id;
    const char *type;
    const char *output_flags;
    const char *get_name(void *type_data);
    void *(*create)(obs_data_t *settings, obs_source_t *source);
    void (*destroy)(void *data);
    void (*update)(void *data, obs_data_t *settings);
    void (*video_render)(void *data, gs_effect_t *effect);
    void (*video_tick)(void *data, float seconds);
    void (*get_width)(void *data);
    void (*get_height)(void *data);
    obs_properties_t *(*get_properties)(void *data);
    void (*get_defaults)(obs_data_t *settings);
} obs_source_info;

#define OBS_DECLARE_MODULE() \
    EXPORT struct obs_module_info *obs_module_get_info(void)

#define UNUSED_PARAMETER(x) (void)(x)

#endif