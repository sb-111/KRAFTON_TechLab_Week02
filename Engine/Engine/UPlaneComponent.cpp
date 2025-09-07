#include "UPlaneComponent.h"
#include "CEngine.h"
UPlaneComponent::UPlaneComponent()
{
	VertexBuffer = GeometryVertexBufferManager::GetInstance().GetCubeVertexBuffer();
	NumVertices = GeometryVertexBufferManager::GetInstance().GetNumCubeVertices();

	// 상수 버퍼 생성
	FMatrix modelMat = USceneComponent::GetModelMatrix();
	D3DUtil::CreateCBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),&ConstantBuffer,modelMat,sizeof(FMVPConstants));
}

void UPlaneComponent::UpdateConstantBuffer()
{
	// Write Model Matrix to Constant Buffer
	FMatrix modelMat = USceneComponent::GetModelMatrix();
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ConstantBuffer,modelMat);
}

void UPlaneComponent::Render()
{
	UINT stride = sizeof(FVertex);
	UINT offset = 0;
	CEngine::gpCEngine->GetDeviceContext()->IASetVertexBuffers(0, 1, &VertexBuffer, &stride, &offset);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(0, 1, &ConstantBuffer);
	CEngine::gpCEngine->GetDeviceContext()->Draw(NumVertices, 0);
}
