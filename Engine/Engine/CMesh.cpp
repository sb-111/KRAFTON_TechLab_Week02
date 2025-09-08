#include "CMesh.h"
#include "CEngine.h"

CMesh::CMesh(const FVertex* vertices,uint32 vertexCount)
{
	D3DUtil::CreateVertexBuffer(vertices,&VertexBuffer,vertexCount * sizeof(FVertex));
	VertexCount = vertexCount;
	Stride = sizeof(FVertex);
}

CMesh::CMesh(const FVertex* vertices,uint32 vertexCount,uint32* indices,uint32 indexCount)
{
	D3DUtil::CreateVertexBuffer(vertices,&VertexBuffer,vertexCount * sizeof(FVertex));
	VertexCount = vertexCount;
	D3DUtil::CreateIndexBuffer(indices,&IndexBuffer,indexCount * sizeof(FVertex));
	IndexCount = indexCount;
	Stride = sizeof(FVertex);
}
CMesh::~CMesh()
{
	if(VertexBuffer != nullptr)
	{
		VertexBuffer->Release();
	}
	if(IndexBuffer != nullptr)
	{
		IndexBuffer != nullptr;
	}
}
void CMesh::Draw()
{
	CEngine::gpCEngine->GetDeviceContext()->IASetVertexBuffers(0,1,&VertexBuffer,&Stride,&Offset);
	if(IndexBuffer != nullptr)
	{
		CEngine::gpCEngine->GetDeviceContext()->IASetIndexBuffer(IndexBuffer,DXGI_FORMAT_R32_UINT,Offset);
		CEngine::gpCEngine->GetDeviceContext()->DrawIndexed(IndexCount,0,0);
	}
	CEngine::gpCEngine->GetDeviceContext()->Draw(VertexCount,0);
}