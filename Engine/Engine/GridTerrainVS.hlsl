cbuffer TransformCBuffer : register(b0)
{
    float4x4 Model;
}

cbuffer CommonCBUffer : register(b1)
{
    float4x4 View;
    float4x4 Perspective;
}

struct VS_INPUT
{
    float4 position : POSITION; // input position
    float4 color : COLOR; // input color 
};

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position
    float4 posWorld : POSITION;
};

PS_INPUT mainVS(VS_INPUT input)
{
    PS_INPUT output;
    output.position = mul(Model, input.position);
    output.posWorld = output.position;
    
    output.position = mul(View, output.position);
    output.position = mul(Perspective, output.position);
    
    return output;
}