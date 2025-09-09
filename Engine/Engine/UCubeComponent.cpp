#pragma once
#include "UCubeComponent.h"
#include "CEngine.h"

//void UCubeComponent::Initialize()
//{
//
//}

UCubeComponent::UCubeComponent()
{
	pMesh = GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::CubeMeshID);
	pPSO = PSO::SimplePSO;
	// 상수 버퍼 생성
	FMatrix modelMat = GetModelMatrix();
	D3DUtil::CreateCBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),&ConstantBuffer, modelMat, sizeof(FModelCBuffer));

	ClassPrivate = StaticClass();
}

void UCubeComponent::UpdateConstantBuffer()
{
	// Write Model Matrix to Constant Buffer
	FMatrix modelMat = GetModelMatrix();
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(), ConstantBuffer,modelMat);
}

