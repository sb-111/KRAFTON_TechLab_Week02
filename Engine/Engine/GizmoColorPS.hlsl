#define GIZMOCOLOR_CBUFFER b3
   
cbuffer GizmoColorCBuffer : register(GIZMOCOLOR_CBUFFER)
{
    float4 color;
}

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position
    float4 color : COLOR;
};
float4 mainPS(PS_INPUT input) : SV_Target
{
    return color;
}