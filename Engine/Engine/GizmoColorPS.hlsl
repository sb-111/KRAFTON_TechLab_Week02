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
cbuffer PickCB : register(b2)
{
    int Pick;
    int ObjectID;
    int2 Padding;
}
cbuffer GizmoColorCBuffer : register(GIZMOCOLOR_CBUFFER)
{
    float4 GizmoColor;
}

struct PS_INPUT
{
    float4 position : SV_POSITION; // Transformed position
    float4 color : COLOR;
};

float4 mainPS(PS_INPUT input) : SV_Target
{  
    float4 color = GizmoColor;
    if(Pick == ObjectID)
    {
        color = (GizmoColor + float4(0.2, 0.2, 0.2, 1.0f) * float4(1.5, 1.5, 1.5, 1.0f));
    }
    return color;
}