cmake_minimum_required(VERSION 3.15)
project(obs-anime-filter VERSION 1.0.0 LANGUAGES C CXX)

# ---- Configuração Windows/MSVC ----
if(MSVC)
    add_compile_options(/W4 /permissive- /MP)
    add_link_options(/OPT:REF /OPT:ICF)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -fPIC)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Localização do OBS Studio ----
# Ajuste se seu OBS estiver em outro lugar
set(OBS_INSTALL_DIR "C:/Program Files/obs-studio" CACHE PATH "OBS Studio install directory")
set(OBS_INCLUDE_DIR "${OBS_INSTALL_DIR}/include" CACHE PATH "OBS include directory")
set(OBS_LIB_DIR "${OBS_INSTALL_DIR}/lib" CACHE PATH "OBS lib directory")

# ---- Dependências do OBS ----
find_path(OBS_FRONTEND_API obs-frontend-api.h
    PATHS ${OBS_INCLUDE_DIR}
    NO_DEFAULT_PATH
)
find_library(OBS_LIB obs
    PATHS ${OBS_LIB_DIR}
    NO_DEFAULT_PATH
)

if(NOT OBS_FRONTEND_API OR NOT OBS_LIB)
    message(FATAL_ERROR "OBS Studio não encontrado em ${OBS_INSTALL_DIR}. Ajuste OBS_INSTALL_DIR no CMake.")
endif()

# ---- Plugin ----
add_library(obs-anime-filter MODULE
    src/anime_filter.c
    src/plugin.c
)

target_include_directories(obs-anime-filter PRIVATE
    ${OBS_INCLUDE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(obs-anime-filter PRIVATE ${OBS_LIB})

# ---- Copia shader HLSL para pasta de build ----
file(COPY shaders/anime_filter.hlsl DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/shaders)

# ---- Instalação (opcional: copia pra pasta de plugins do OBS) ----
install(TARGETS obs-anime-filter
    LIBRARY DESTINATION "${OBS_INSTALL_DIR}/obs-plugins"
)
install(FILES shaders/anime_filter.hlsl
    DESTINATION "${OBS_INSTALL_DIR}/obs-plugins/obs-anime-filter/shaders"
)