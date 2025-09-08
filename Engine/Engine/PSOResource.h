#pragma once

#include "D3DUtil.h"
#include "PipelineStateObject.h"

namespace PSO
{
extern ID3D11DepthStencilState* SimpleDSS;
extern ID3D11DepthStencilState* GizmoDSS;

extern ID3D11RasterizerState* RasterizerState;
extern ID3D11RasterizerState* GizmoRasterizerState;
extern ID3D11RasterizerState* GridTerrainRasterizerState;

extern ID3D11InputLayout* SimpleInputLayout;

extern ID3D11VertexShader* SimpleVS;
extern ID3D11VertexShader* GridTerrainVS;

extern ID3D11PixelShader* SimplePS;
extern ID3D11PixelShader* PickingPS;
extern ID3D11PixelShader* GridTerrainPS;

extern CPipelineStateObject* SimplePSO;
extern CPipelineStateObject* PickingPSO;
extern CPipelineStateObject* GizmoPSO;
extern CPipelineStateObject* GridTerrainPSO;


void InitPSOResource();
void ReleasePSOResource();
}