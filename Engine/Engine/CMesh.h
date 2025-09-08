#pragma once
#include "D3DUtil.h"
#include "Typedef.h"
#include "FVertex.h"
struct CMesh
{
	ID3D11Buffer* VertexBuffer = nullptr;
	uint32 VertexCount = 0;
	ID3D11Buffer* IndexBuffer = nullptr;
	uint32 IndexCount = 0;
	uint32 Stride;
	uint32 Offset = 0;

public:
	CMesh(const FVertex* vertices,const uint32 vertexCount,uint32* indices,uint32 indexCount);
	CMesh(const FVertex* vertices,const uint32 vertexCount);

	~CMesh();
	void Draw();
};