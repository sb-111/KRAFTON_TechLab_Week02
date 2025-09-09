Texture2D gridTexture : register(t0);
SamplerState gridSampler : register(s0);

struct PS_INPUT
{
    float4 posH : SV_POSITION; // Transformed position
    float4 posWorld : POSITION;
};

cbuffer GridCBuffer : register(b0)
{
    float4 CamPos;
};

float4 mainPS(PS_INPUT input) : SV_Target
{ 
    float2 uv = float2(input.posWorld.x, input.posWorld.z) + float2(10.0f, 10.0f);
    uv /= 20.0f; 
    
    //uint texW, texH, mipLevels;
    //gridTexture.GetDimensions(texW, texH, mipLevels);

    //float lod = length(CamPos.xyz - input.posW.xyz) * 0.05; // 임의 스케일
     
    //lod = clamp(lod, 0.0, (float) (1));
    
    //float dist = length(CamPos.xyz - input.posW.xyz);
    
    //float4 color = gridTexture.SampleLevel(gridSampler, uv, 1);
    float4 color = gridTexture.Sample(gridSampler, uv);
    return color;
}