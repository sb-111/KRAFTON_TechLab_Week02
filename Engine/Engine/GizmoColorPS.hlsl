#define GIZMOCOLOR_CBUFFER b3
#define PICKING_CBUFFER b2
cbuffer TransformCBuffer : register(b0)
{
    float4x4 Model;
}

cbuffer CommonCBUffer : register(b1)
{
    float4x4 View;
    float4x4 Perspective;
} 
cbuffer PickCB : register(PICKING_CBUFFER)
{
    int Pick;
    int ObjectID;
    int2 Padding;
}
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