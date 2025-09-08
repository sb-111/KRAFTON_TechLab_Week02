#pragma once

#include "D3DUtil.h"
#include "PipelineStateObject.h"

class CGizmo
{
protected:
	ID3D11Buffer* VertexBuffer = nullptr;
	ID3D11Buffer* IndexBuffer = nullptr;
	CPipelineStateObject* PSO = nullptr;

	virtual void Render();
};