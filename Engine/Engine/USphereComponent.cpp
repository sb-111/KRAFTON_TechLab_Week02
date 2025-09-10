#include "USphereComponent.h"
#include "CEngine.h"

USphereComponent::USphereComponent()
{
	pMesh = GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::SphereMeshID);
	pPSO = PSO::SimplePSO;
	//VertexBuffer = GeometryVertexBufferManager::GetInstance().GetSphereVertexBuffer();
	//NumVertices = GeometryVertexBufferManager::GetInstance().GetNumSphereVertices();
	//
	//// 상수 버퍼 생성
	//FMatrix modelMat = USceneComponent::GetModelMatrix();
	//D3DUtil::CreateCBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),&ConstantBuffer,modelMat,sizeof(FMVPConstants));
}

//void USphereComponent::UpdateConstantBuffer()
//{
//	// Write Model Matrix to Constant Buffer
//	FMatrix modelMat = USceneComponent::GetModelMatrix();
//	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ConstantBuffer,modelMat);
//} 
//
//void USphereComponent::Render()
//{
//	UINT stride = sizeof(FVertex);
//	UINT offset = 0;
//	CEngine::gpCEngine->GetDeviceContext()->IASetVertexBuffers(0,1,&VertexBuffer, &stride, &offset);
//	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(0, 1, &ConstantBuffer);
//	CEngine::gpCEngine->GetDeviceContext()->Draw(NumVertices, 0);
//}
