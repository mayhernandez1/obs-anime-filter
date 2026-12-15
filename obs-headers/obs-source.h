/*
 * Minimal OBS source header for plugin compilation
 */

#ifndef OBS_SOURCE_H
#define OBS_SOURCE_H

#include "obs-module.h"

typedef struct obs_source_t obs_source_t;
typedef struct obs_data_t obs_data_t;
typedef struct obs_properties_t obs_properties_t;
typedef struct gs_effect_t gs_effect_t;
typedef struct gs_eparam_t gs_eparam_t;
typedef struct gs_texture_t gs_texture_t;

typedef void (*obs_source_enum_proc_t)(obs_source_t *source, void *data);

uint32_t obs_source_get_width(obs_source_t *source);
uint32_t obs_source_get_height(obs_source_t *source);
gs_texture_t *obs_source_get_texture(obs_source_t *source);
void obs_source_draw(obs_source_t *source, gs_texture_t *texture, int x, int y, uint32_t width, uint32_t height);

#endif