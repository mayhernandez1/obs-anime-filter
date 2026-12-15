// anime_filter.c — Filtro OBS "Anime/Toon" (C99, minimal)
#include <obs.h>

#define SHADER_FILE "anime_filter.hlsl"

struct anime_filter_data {
    obs_source_t *context;
    gs_effect_t  *effect;
    gs_eparam_t  *param_outline_thickness;
    gs_eparam_t  *param_color_steps;
    gs_eparam_t  *param_shadow_bias;
    gs_eparam_t  *param_saturation;
    gs_eparam_t  *param_contrast;
    gs_eparam_t  *param_outline_color;
    gs_eparam_t  *param_texel_size;
    gs_eparam_t  *param_time;

    float outline_thickness;
    int   color_steps;
    float shadow_bias;
    float saturation;
    float contrast;
    float outline_color[3];
    float time;
};

static const float DEFAULT_OUTLINE_THICKNESS = 0.002f;
static const int   DEFAULT_COLOR_STEPS       = 4;
static const float DEFAULT_SHADOW_BIAS       = 0.15f;
static const float DEFAULT_SATURATION        = 1.1f;
static const float DEFAULT_CONTRAST          = 1.05f;
static const float DEFAULT_OUTLINE_COLOR[3]  = { 0.0f, 0.0f, 0.0f };

static inline void vec3_set(float *dst, float r, float g, float b)
{
    dst[0] = r; dst[1] = g; dst[2] = b;
}

static void anime_filter_update(void *data, obs_data_t *settings)
{
    struct anime_filter_data *filter = data;

    filter->outline_thickness = (float)obs_data_get_double(settings, "outline_thickness");
    filter->color_steps       = (int)obs_data_get_int(settings, "color_steps");
    filter->shadow_bias       = (float)obs_data_get_double(settings, "shadow_bias");
    filter->saturation        = (float)obs_data_get_double(settings, "saturation");
    filter->contrast          = (float)obs_data_get_double(settings, "contrast");

    double color_arr[3] = { 0, 0, 0 };
    obs_data_get_array(settings, "outline_color", color_arr, 3);
    vec3_set(filter->outline_color, (float)color_arr[0], (float)color_arr[1], (float)color_arr[2]);

    if (filter->outline_thickness < 0.0005f) filter->outline_thickness = 0.0005f;
    if (filter->outline_thickness > 0.01f)   filter->outline_thickness = 0.01f;
    if (filter->color_steps < 2) filter->color_steps = 2;
    if (filter->color_steps > 8) filter->color_steps = 8;
    if (filter->shadow_bias < 0.0f) filter->shadow_bias = 0.0f;
    if (filter->shadow_bias > 0.5f) filter->shadow_bias = 0.5f;
    if (filter->saturation < 0.0f) filter->saturation = 0.0f;
    if (filter->saturation > 2.0f) filter->saturation = 2.0f;
    if (filter->contrast < 0.5f) filter->contrast = 0.5f;
    if (filter->contrast > 2.0f) filter->contrast = 2.0f;
}

static void *anime_filter_create(obs_data_t *settings, obs_source_t *context)
{
    struct anime_filter_data *filter = bzalloc(sizeof(struct anime_filter_data));
    filter->context = context;

    char *shader_path = obs_module_file(SHADER_FILE);
    filter->effect = gs_effect_create_from_file(shader_path, NULL);
    bfree(shader_path);

    if (!filter->effect) {
        return NULL;
    }

    filter->param_outline_thickness = gs_effect_get_param_by_name(filter->effect, "outlineThickness");
    filter->param_color_steps       = gs_effect_get_param_by_name(filter->effect, "colorSteps");
    filter->param_shadow_bias       = gs_effect_get_param_by_name(filter->effect, "shadowBias");
    filter->param_saturation        = gs_effect_get_param_by_name(filter->effect, "saturation");
    filter->param_contrast          = gs_effect_get_param_by_name(filter->effect, "contrast");
    filter->param_outline_color     = gs_effect_get_param_by_name(filter->effect, "outlineColor");
    filter->param_texel_size        = gs_effect_get_param_by_name(filter->effect, "texelSize");
    filter->param_time              = gs_effect_get_param_by_name(filter->effect, "time");

    filter->outline_thickness = DEFAULT_OUTLINE_THICKNESS;
    filter->color_steps       = DEFAULT_COLOR_STEPS;
    filter->shadow_bias       = DEFAULT_SHADOW_BIAS;
    filter->saturation        = DEFAULT_SATURATION;
    filter->contrast          = DEFAULT_CONTRAST;
    vec3_set(filter->outline_color, DEFAULT_OUTLINE_COLOR[0], DEFAULT_OUTLINE_COLOR[1], DEFAULT_OUTLINE_COLOR[2]);
    filter->time = 0.0f;

    anime_filter_update(filter, settings);
    return filter;
}

static void anime_filter_destroy(void *data)
{
    struct anime_filter_data *filter = data;
    if (filter->effect) gs_effect_destroy(filter->effect);
    bfree(filter);
}

static void anime_filter_render(void *data, gs_effect_t *effect)
{
    UNUSED_PARAMETER(effect);
    struct anime_filter_data *filter = data;

    if (!filter->effect) return;

    gs_texture_t *input_tex = obs_source_get_texture(filter->context);
    if (!input_tex) return;

    uint32_t width  = gs_texture_get_width(input_tex);
    uint32_t height = gs_texture_get_height(input_tex);
    struct vec2 texel_size = { 1.0f / (float)width, 1.0f / (float)height };

    filter->time += 1.0f / 60.0f;

    gs_effect_set_float(filter->param_outline_thickness, filter->outline_thickness);
    gs_effect_set_int(filter->param_color_steps, filter->color_steps);
    gs_effect_set_float(filter->param_shadow_bias, filter->shadow_bias);
    gs_effect_set_float(filter->param_saturation, filter->saturation);
    gs_effect_set_float(filter->param_contrast, filter->contrast);
    gs_effect_set_vec3(filter->param_outline_color, filter->outline_color);
    gs_effect_set_vec2(filter->param_texel_size, &texel_size);
    gs_effect_set_float(filter->param_time, filter->time);

    while (gs_effect_loop(filter->effect, "Draw")) {
        obs_source_draw(filter->context, input_tex, 0, 0, 0);
    }
}

static obs_properties_t *anime_filter_properties(void *data)
{
    UNUSED_PARAMETER(data);
    obs_properties_t *props = obs_properties_create();

    obs_properties_add_float_slider(props, "outline_thickness",
        "Espessura do Contorno", 0.0005, 0.01, 0.0001);

    obs_properties_add_int_slider(props, "color_steps",
        "Niveis de Cor (Cel Shading)", 2, 8, 1);

    obs_properties_add_float_slider(props, "shadow_bias",
        "Sombra Estilo Anime", 0.0, 0.5, 0.01);

    obs_properties_add_float_slider(props, "saturation",
        "Saturacao", 0.0, 2.0, 0.01);

    obs_properties_add_float_slider(props, "contrast",
        "Contraste", 0.5, 2.0, 0.01);

    obs_properties_add_color(props, "outline_color", "Cor do Contorno");

    return props;
}

static void anime_filter_defaults(obs_data_t *settings)
{
    obs_data_set_default_double(settings, "outline_thickness", DEFAULT_OUTLINE_THICKNESS);
    obs_data_set_default_int(settings, "color_steps", DEFAULT_COLOR_STEPS);
    obs_data_set_default_double(settings, "shadow_bias", DEFAULT_SHADOW_BIAS);
    obs_data_set_default_double(settings, "saturation", DEFAULT_SATURATION);
    obs_data_set_default_double(settings, "contrast", DEFAULT_CONTRAST);
    obs_data_set_default_array(settings, "outline_color", DEFAULT_OUTLINE_COLOR, 3);
}

struct obs_source_info anime_filter_info = {
    .id             = "anime_filter",
    .type           = OBS_SOURCE_TYPE_FILTER,
    .output_flags   = OBS_SOURCE_VIDEO,
    .get_name       = (const char *(*)(void *)) "Anime/Toon Filter",
    .create         = anime_filter_create,
    .destroy        = anime_filter_destroy,
    .update         = anime_filter_update,
    .video_render   = anime_filter_render,
    .get_properties = anime_filter_properties,
    .get_defaults   = anime_filter_defaults,
};

bool obs_module_load(void)
{
    obs_register_source(&anime_filter_info);
    return true;
}

void obs_module_unload(void)
{
}