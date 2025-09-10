#pragma once

#include "D3DUtil.h"
#include "Typedef.h"

class CPipelineStateObject
{
public:
	CPipelineStateObject() {};
	void SetRenderState();
public:
	//참조만 하는 형태
	ID3D11BlendState* BlendState = nullptr;
	D3D_PRIMITIVE_TOPOLOGY Topology = D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST;
	ID3D11DepthStencilState* DepthStencilState = nullptr;
	ID3D11RasterizerState* RasterizerState= nullptr;
	ID3D11InputLayout* Inputlayout= nullptr;
	ID3D11VertexShader* VS= nullptr;
	ID3D11PixelShader* PS= nullptr;
	
	UINT StencilRef = 0;
}; 