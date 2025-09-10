Texture2D NoiseTex : register (t0);
SamplerState NoiseSampler : register(s0);

struct VS_INPUT
{
    float4 position : POSITION; // input position
    float4 color : COLOR; // input color 
};

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position
    float4 color : COLOR;
};

const float speed = 70.;
const float dist = 560.;
const float zoom = 0.0004;

const float3 color1 = float3(0.168, 0.811, 0.941);
const float3 color2 = float3(0.168, 0.933, 0.424);

float4 mainPS(PS_INPUT input) : SV_Target
{ 
    //float2 fragCoord = input.position.xy;
    //float a = max(0.0, 1.0 - distance(fragCoord, 96 * 0.5) / max(dist, 1e-6));
    // 
    ////float2 textureCoord = float2(fragCoord.x, fragCoord.y - iTime * speed);
    //float2 textureCoord = float2(fragCoord.x, fragCoord.y);
    //float i = NoiseTex.Sample(NoiseSampler, textureCoord * zoom).r;
    //
    //// 동일 로직: a = (a*a) / (i/10)
    //a *= a;
    //a /= max(i * 0.1, 1e-6); // divide-by-zero 방지
    //
    //float3 color = color1 * a;
    //
    //return float4(color, 1.0);
    //
    //return noise;
    
    return float4(236, 213, 227, 1.0f);
}
