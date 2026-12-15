cmake_minimum_required(VERSION 3.15)
project(obs-anime-filter VERSION 1.0.0 LANGUAGES C)

if(MSVC)
    add_compile_options(/W4 /permissive- /MP)
    add_link_options(/OPT:REF /OPT:ICF /DLL /DELAYLOAD:obs.dll)
else()
    add_compile_options(-Wall -Wextra -fPIC)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Headers locais
set(OBS_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/obs-headers")

add_library(obs-anime-filter MODULE
    src/anime_filter.c
    src/plugin.c
)

target_include_directories(obs-anime-filter PRIVATE
    ${OBS_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(obs-anime-filter PRIVATE delayimp.lib)

set_target_properties(obs-anime-filter PROPERTIES
    PREFIX ""
    SUFFIX ".dll"
)

# Copia shader
file(COPY shaders/anime_filter.hlsl DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/shaders)

# Instalação
install(TARGETS obs-anime-filter LIBRARY DESTINATION "obs-plugins")
install(FILES shaders/anime_filter.hlsl DESTINATION "obs-plugins/obs-anime-filter/shaders")