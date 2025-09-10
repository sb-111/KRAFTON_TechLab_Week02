#pragma once
#include "USceneComponent.h"
#include "D3DUtil.h"
#include "FVertex.h"
#include "FConstant.h"
#include "GeometryVertexBufferManager.h"
#include "PipelineStateObject.h"
// 렌더링 기능이 포함된 컴포넌트
class UPrimitiveComponent : public USceneComponent
{
public:
	UPrimitiveComponent();
	virtual ~UPrimitiveComponent() 
	{
		if(ConstantBuffer)
		{
			ConstantBuffer->Release();
			ConstantBuffer = nullptr;
		}
	}

	/*virtual void Initialize() = 0;*/
	void Render(bool usePSO = true);
	void UpdateConstantBuffer();

	void SetMesh(CMesh* mesh)
	{
		pMesh = mesh;
	}
	void SetPSO(CPipelineStateObject* pso)
	{
		pPSO = pso;
	}

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::UPrimitiveComponent,
				USceneComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
protected:
	// ======= 공유 데이터 (GeometryVetexBufferManager로부터 포인터를 받아옴) =======
	CMesh* pMesh = nullptr;
	CPipelineStateObject* pPSO = nullptr;
	// ======= 인스턴스가 별도로 소유하는 개별 데이터 =======
	ID3D11Buffer* ConstantBuffer = nullptr;

}; 