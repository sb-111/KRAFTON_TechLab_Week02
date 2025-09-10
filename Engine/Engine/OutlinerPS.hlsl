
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

float4 mainPS(PS_INPUT input) : SV_Target
{
    return float4(0, 0, 0, 1.0f);
}
