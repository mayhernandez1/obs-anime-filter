cmake_minimum_required(VERSION 3.15)
project(obs-anime-filter VERSION 1.0.0 LANGUAGES C CXX)

if(MSVC)
    add_compile_options(/W4 /permissive- /MP)
    add_link_options(/OPT:REF /OPT:ICF)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -fPIC)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Headers locais do OBS (mínimos necessários)
set(OBS_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/obs-headers")

add_library(obs-anime-filter MODULE
    src/anime_filter.c
    src/plugin.c
)

target_include_directories(obs-anime-filter PRIVATE
    ${OBS_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

# Windows: delay-load obs.dll (carregado pelo OBS em runtime)
if(MSVC)
    target_link_libraries(obs-anime-filter PRIVATE delayimp.lib)
    set_target_properties(obs-anime-filter PROPERTIES
        LINK_FLAGS "/DELAYLOAD:obs.dll"
        PREFIX ""
        SUFFIX ".dll"
    )
endif()

# Copia shader HLSL para pasta de build
file(COPY shaders/anime_filter.hlsl DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/shaders)

# Instalação
install(TARGETS obs-anime-filter
    LIBRARY DESTINATION "obs-plugins"
)
install(FILES shaders/anime_filter.hlsl
    DESTINATION "obs-plugins/obs-anime-filter/shaders"
)