#pragma once

#include "D3DUtil.h"
#include "PipelineStateObject.h"

namespace PSO
{
extern ID3D11DepthStencilState* SimpleDSS;
extern ID3D11DepthStencilState* DepthGizmoDSS;
extern ID3D11DepthStencilState* NoDepthGizmoDSS;
extern ID3D11DepthStencilState* OutlinerMaskDSS;

extern ID3D11RasterizerState* RasterizerState;
extern ID3D11RasterizerState* GizmoCullBackRSS;
extern ID3D11RasterizerState* GizmoCullNoneRSS;
extern ID3D11RasterizerState* GridTerrainRasterizerState;

extern ID3D11InputLayout* SimpleInputLayout;

extern ID3D11VertexShader* SimpleVS;
extern ID3D11VertexShader* GridTerrainVS;

extern ID3D11PixelShader* SimplePS;
extern ID3D11PixelShader* PickingPS;
extern ID3D11PixelShader* GridTerrainPS;
extern ID3D11PixelShader* GizmoColorPS;

extern CPipelineStateObject* SimplePSO;
extern CPipelineStateObject* PickingPSO;
extern CPipelineStateObject* GizmoWorldAxisPSO;
extern CPipelineStateObject* GizmoTransformPSO;
extern CPipelineStateObject* GridTerrainPSO;
extern CPipelineStateObject* OutlinerDrawPSO;
extern CPipelineStateObject* OutlinerMaskPSO;

void InitPSOResource();
void ReleasePSOResource();
}