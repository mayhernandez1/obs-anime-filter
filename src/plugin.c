// plugin.c — Entry point do plugin OBS
#include <obs.h>

extern struct obs_source_info anime_filter_info;

OBS_DECLARE_MODULE()
OBS_MODULE_USE_DEFAULT_LOCALE("obs-anime-filter", "en-US")

bool obs_module_load(void)
{
    obs_register_source(&anime_filter_info);
    return true;
}

void obs_module_unload(void)
{
}