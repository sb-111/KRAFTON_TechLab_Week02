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

	//ClassPrivate = StaticClass();
}


