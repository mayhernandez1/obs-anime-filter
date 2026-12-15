// anime_filter.hlsl — Shader HLSL para OBS (DirectX 11)
// Estilo Anime/Toon: quantização de cor + contorno (Sobel) + sombra estilo anime

cbuffer AnimeFilterParams : register(b0)
{
    float outlineThickness;   // 0.0005 - 0.005
    int   colorSteps;         // 3 - 6
    float shadowBias;         // 0.0 - 0.3
    float saturation;         // 0.5 - 1.5
    float contrast;           // 0.8 - 1.3
    float3 outlineColor;      // RGB (geralmente 0,0,0)
    float2 texelSize;         // 1.0 / textureSize
    float time;               // tempo para animações futuras
};

Texture2D<float4> inputTexture : register(t0);
SamplerState linearSampler : register(s0);

struct VSOutput
{
    float4 pos : SV_Position;
    float2 uv  : TEXCOORD0;
};

VSOutput VSMain(uint vertexID : SV_VertexID)
{
    VSOutput output;
    // Full-screen triangle
    float2 positions[3] = { float2(-1,  3), float2( 3, -1), float2(-1, -1) };
    float2 uvs[3]       = { float2( 0,  2), float2( 2,  0), float2( 0,  0) };
    output.pos = float4(positions[vertexID], 0, 1);
    output.uv  = uvs[vertexID];
    return output;
}

float Luminance(float3 c)
{
    return dot(c, float3(0.2126, 0.7152, 0.0722));
}

float3 QuantizeColor(float3 color, int steps)
{
    float l = Luminance(color);
    float q = floor(l * steps) / steps;
    return float3(q) * color / max(l, 0.001);
}

// Sobel edge detection no domínio da luminância
float EdgeFactor(float2 uv)
{
    float gx = 0, gy = 0;
    // Kernel Sobel 3x3
    // Gx: -1 0 1  -2 0 2  -1 0 1
    // Gy: -1 -2 -1  0 0 0  1 2 1
    [unroll] for (int y = -1; y <= 1; y++)
    {
        [unroll] for (int x = -1; x <= 1; x++)
        {
            float2 offset = float2(x, y) * texelSize;
            float l = Luminance(inputTexture.Sample(linearSampler, uv + offset).rgb);
            int idx = (y + 1) * 3 + (x + 1);
            // Gx weights
            static const float wx[9] = { -1, 0, 1, -2, 0, 2, -1, 0, 1 };
            // Gy weights
            static const float wy[9] = { -1, -2, -1, 0, 0, 0, 1, 2, 1 };
            gx += l * wx[idx];
            gy += l * wy[idx];
        }
    }
    float edge = length(float2(gx, gy));
    // Threshold suave
    return smoothstep(0.02, 0.08, edge);
}

float4 PSMain(VSOutput input) : SV_Target
{
    float3 color = inputTexture.Sample(linearSampler, input.uv).rgb;

    // 1. Saturação
    float l = Luminance(color);
    float3 satColor = lerp(float3(l, l, l), color, saturation);

    // 2. Contraste
    float3 adjColor = (satColor - 0.5) * contrast + 0.5;

    // 3. Quantização (cel shading)
    float3 toonColor = QuantizeColor(adjColor, colorSteps);

    // 4. Sombra estilo anime (áreas escuras ficam mais escuras)
    float shadow = step(Luminance(toonColor), shadowBias);
    toonColor = lerp(toonColor, toonColor * 0.6, shadow);

    // 5. Contorno
    float edge = EdgeFactor(input.uv) * outlineThickness * 100.0;

    // 6. Composição final
    float3 finalColor = lerp(toonColor, outlineColor, saturate(edge));

    return float4(finalColor, 1.0);
}