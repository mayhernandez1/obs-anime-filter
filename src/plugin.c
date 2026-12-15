// plugin.c — Entry point do plugin OBS
#include <obs-module.h>

// Declaração do filtro (definido em anime_filter.c)
extern struct obs_source_info anime_filter_info;

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-anime-filter", "en-US")

bool obs_module_load(void)
{
    obs_register_source(&anime_filter_info);
    blog(LOG_INFO, "[obs-anime-filter] Plugin carregado com sucesso");
    return true;
}

void obs_module_unload(void)
{
    blog(LOG_INFO, "[obs-anime-filter] Plugin descarregado");
}