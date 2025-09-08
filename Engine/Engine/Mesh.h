#pragma once
#include "D3DUtil.h"
#include "Typedef.h"
struct FMesh
{
	ID3D11Buffer* VertexBuffer;
	ID3D11Buffer* IndexBuffer;
	uint32 Stride;
	uint32 VertexBufferSize;
	uint32 IndexBufferSize;
};