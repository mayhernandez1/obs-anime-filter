/*
 * Minimal OBS main header for plugin compilation
 */

#ifndef OBS_H
#define OBS_H

#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include "obs-module.h"

typedef struct vec3 {
    float x, y, z;
} vec3;

#define bzalloc(size) calloc(1, size)
#define bfree(ptr) free(ptr)

typedef struct obs_data_t obs_data_t;
typedef struct obs_properties_t obs_properties_t;
typedef struct gs_effect_t gs_effect_t;
typedef struct gs_eparam_t gs_eparam_t;
typedef struct gs_texture_t gs_texture_t;

obs_data_t *obs_data_create(void);
void obs_data_release(obs_data_t *data);
double obs_data_get_double(obs_data_t *data, const char *name);
int obs_data_get_int(obs_data_t *data, const char *name);
const char *obs_data_get_string(obs_data_t *data, const char *name);
void obs_data_get_array(obs_data_t *data, const char *name, double *array, size_t max_len);
void obs_data_set_default_double(obs_data_t *data, const char *name, double val);
void obs_data_set_default_int(obs_data_t *data, const char *name, int val);
void obs_data_set_default_string(obs_data_t *data, const char *name, const char *val);
void obs_data_set_default_array(obs_data_t *data, const char *name, const double *array, size_t len);

obs_properties_t *obs_properties_create(void);
void obs_properties_destroy(obs_properties_t *props);
void obs_properties_add_float_slider(obs_properties_t *props, const char *name, const char *desc, double min, double max, double step);
void obs_properties_add_int_slider(obs_properties_t *props, const char *name, const char *desc, int min, int max, int step);
void obs_properties_add_color(obs_properties_t *props, const char *name, const char *desc);

#define blog(level, fmt, ...) ((void)0)
#define LOG_DEBUG 0
#define LOG_INFO 1
#define LOG_WARNING 2
#define LOG_ERROR 3

gs_effect_t *gs_effect_create_from_file(const char *file, char **error_string);
void gs_effect_destroy(gs_effect_t *effect);
gs_eparam_t *gs_effect_get_param_by_name(gs_effect_t *effect, const char *name);
void gs_effect_set_float(gs_eparam_t *param, float val);
void gs_effect_set_int(gs_eparam_t *param, int val);
void gs_effect_set_vec2(gs_eparam_t *param, const struct vec2 *val);
void gs_effect_set_vec3(gs_eparam_t *param, const float *val);
bool gs_effect_loop(gs_effect_t *effect, const char *technique);

uint32_t gs_texture_get_width(gs_texture_t *tex);
uint32_t gs_texture_get_height(gs_texture_t *tex);

const char *obs_module_file(const char *file);

void obs_register_source(const struct obs_source_info *info);

uint32_t obs_source_get_width(obs_source_t *source);
uint32_t obs_source_get_height(obs_source_t *source);
gs_texture_t *obs_source_get_texture(obs_source_t *source);
void obs_source_draw(obs_source_t *source, gs_texture_t *texture, int x, int y, uint32_t width, uint32_t height);

#endif