# obs-anime-filter
Plugin nativo do OBS Studio (C++, Windows, DirectX 11) — Filtro **Anime/Toon (Cel-Shaded)** em tempo real para sua webcam.

## ✨ Efeito
- **Quantização de cor** (cel shading): 2–8 níveis de tons planos
- **Contorno preto (Sobel)**: espessura ajustável, detecta bordas na luminância
- **Sombra estilo anime**: áreas escuras ganham profundidade
- **Saturação/Contraste** ajustáveis
- **Cor do contorno** personalizável
- **Performance**: ~0.5–1ms GPU por frame (1080p), roda a 60/120/144fps tranquilo

## 📦 Pré-requisitos (Windows)
| Ferramenta | Versão mínima | Link |
|------------|---------------|------|
| **Visual Studio** | 2022 (Community OK) | [visualstudio.microsoft.com](https://visualstudio.microsoft.com/) |
| **CMake** | 3.20+ | [cmake.org/download](https://cmake.org/download/) |
| **OBS Studio** | 29.0+ (64-bit) | [obsproject.com](https://obsproject.com/) |
| **Git** (opcional) | — | [git-scm.com](https://git-scm.com/) |

> **Importante**: OBS e Visual Studio devem ser **64-bit (x64)**.

## 🛠️ Build

### 1. Clone / Baixe
```powershell
git clone https://github.com/seu-usuario/obs-anime-filter.git
cd obs-anime-filter
```
Ou baixe o ZIP e extraia.

### 2. Configure o CMake
```powershell
# Ajuste se seu OBS estiver em outro lugar
cmake -B build -G "Visual Studio 17 2022" -A x64 ^
  -DOBS_INSTALL_DIR="C:/Program Files/obs-studio"
```

### 3. Compile
```powershell
cmake --build build --config Release
```

### 4. Instale (copia para pasta de plugins do OBS)
```powershell
cmake --install build --config Release
```
> Requer **Admin** se OBS estiver em `Program Files`.  
> Ou copie manualmente:
> - `build/Release/obs-anime-filter.dll` → `C:\Program Files\obs-studio\obs-plugins\`
> - `shaders/anime_filter.hlsl` → `C:\Program Files\obs-studio\obs-plugins\obs-anime-filter\shaders\`

## 🚀 Uso no OBS
1. Abra o OBS Studio
2. Na sua fonte **Captura de Vídeo (Camera)** → Botão direito → **Filtros**
3. `+` → **Anime/Toon Filter**
4. Ajuste os sliders:
   - **Espessura do Contorno**: 0.001–0.005 (padrão 0.002)
   - **Níveis de Cor**: 3–6 (padrão 4)
   - **Sombra Estilo Anime**: 0.1–0.3 (padrão 0.15)
   - **Saturação**: 1.0–1.3 (padrão 1.1)
   - **Contraste**: 1.0–1.1 (padrão 1.05)
   - **Cor do Contorno**: preto (padrão) ou colorido para estilo "neon outline"

## 🎛️ Presets Rápidos (valores sugeridos)
| Estilo | Outline | Steps | Shadow | Sat | Contrast |
|--------|---------|-------|--------|-----|----------|
| **Anime Clássico** | 0.002 | 4 | 0.15 | 1.1 | 1.05 |
| **Cel Shaded Forte** | 0.003 | 3 | 0.25 | 1.2 | 1.1 |
| **Leve / Semi-Realista** | 0.001 | 6 | 0.05 | 1.0 | 1.0 |
| **Mangá Preto & Branco** | 0.003 | 2 | 0.3 | 0.0 | 1.2 |
| **Neon Outline** | 0.002 | 4 | 0.15 | 1.1 | 1.05 | (Cor: cyan/magenta)

## 🔧 Desenvolvimento
### Estrutura
```
obs-anime-filter/
├── CMakeLists.txt
├── README.md
├── shaders/
│   └── anime_filter.hlsl    # Shader HLSL (DirectX 11)
└── src/
    ├── anime_filter.c       # Implementação do filtro
    └── plugin.c             # Entry point do módulo
```

### Shader (HLSL)
O shader está em `shaders/anime_filter.hlsl`. Principais parâmetros (`cbuffer AnimeFilterParams`):
```hlsl
float outlineThickness;   // Espessura do contorno
int   colorSteps;         // Níveis de quantização
float shadowBias;         // Threshold da sombra
float saturation;         // Saturação
float contrast;           // Contraste
float3 outlineColor;      // Cor do contorno (RGB 0-1)
float2 texelSize;         // 1.0 / resolução da textura
float time;               // Tempo (reservado)
```

### Adicionar novos parâmetros
1. Adicione no `cbuffer` do `.hlsl`
2. Adicione `gs_eparam_t *param_xxx` na struct `anime_filter_data`
3. Obtenha com `gs_effect_get_param_by_name` no `create`
4. Atualize no `update` e `render`
5. Exponha em `anime_filter_properties` e `anime_filter_defaults`

## 🐛 Troubleshooting
| Problema | Solução |
|----------|---------|
| Plugin não aparece no OBS | Verifique se `obs-anime-filter.dll` está em `obs-plugins/` e se o shader `.hlsl` está em `obs-plugins/obs-anime-filter/shaders/` |
| Erro "Falha ao carregar shader" | Confira se o caminho do shader no `anime_filter.c` (`obs_module_file`) bate com a pasta de instalação |
| Filtro não faz nada | Verifique se a fonte é de vídeo (camera, jogo, media). Filtros de vídeo só funcionam em fontes de vídeo. |
| Crash no OBS | Compile em **Debug**, anexe o depurador do VS ao `obs64.exe`, veja o call stack. Logs em `%APPDATA%\obs-studio\logs\` |
| Performance ruim | Reduza resolução da camera (1280x720 @ 60fps é ideal). O shader é leve; gargalo costuma ser captura/encoding. |

## 📄 Licença
MIT — Use, modifique, distribua livremente.

## 🤝 Contribuindo
PRs bem-vindos! Ideias:
- Presets salvos/JSON
- Animação de "scanlines" ou "film grain" no `time`
- Suporte a LUT (.cube) combinada
- Versão Linux/macOS (GLSL/Metal via `gs_effect` cross-platform)

---

**Feito para streamers que querem estilo anime direto no OBS, sem gambiarra.** 🎌