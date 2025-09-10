#include "CScene.h"
#include "PSOResource.h"
#include "PipelineStateObject.h"
#include "CEngine.h"
#include "UCubeComponent.h"
#include "USphereComponent.h"
#include "UPlaneComponent.h"
#include "FObjectFactory.h"
void CScene::ClearScene()
{
	for(AActor* actor : SceneActors)
	{
		if(actor != nullptr)
		{
			delete actor;
		}
	}
	SceneActors.clear();
}
//AActor* CScene::CreateActor()
//{
//	AActor* actor = new AActor();
//	actor->SetRootComponent(new UCubeComponent());
//	SceneActors.push_back(actor);
//	return actor;
//	FObjectFactory::ConstructObject<UCubeComponent>();
//	FObjectFactory::ConstructObject<USphereComponent>();
//	FObjectFactory::ConstructObject<UPlaneComponent>();
//}
AActor* CScene::TestCreateSphere()
{
	AActor* actor = new AActor();
	UPrimitiveComponent* primitive = new UPrimitiveComponent();
	primitive->SetMesh(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::SphereMeshID));
	primitive->SetPSO(PSO::SimplePSO);
	actor->SetRootComponent(primitive);
	SceneActors.push_back(actor);
	return actor;
}


AActor* CScene::TestCreateTestParent()
{
	AActor* actor = new AActor();
	actor->SetRootComponent(new UCubeComponent());

	actor->GetRootComponent()->SetRelativeLocation(FVector(0,0,0));
	SceneActors.push_back(actor);
	return actor;
}

void CScene::DestroySceneComponent(UPrimitiveComponent* primitive)
{
	//루트일 경우 Actor삭제
	if(primitive->GetOwner()->GetRootComponent() == primitive)
	{
		AActor* ownerActor = primitive->GetOwner();
		int sceneActorCount = SceneActors.size();
		for(int i=0;i<sceneActorCount;i++)
		{
			if(SceneActors[i] == ownerActor)
			{
				SceneActors[i] = nullptr;
				break;
			}
		}
		delete ownerActor;
	}
	else
	{
		//primitive의 자식도 모두 삭제되어야한다.
		delete primitive;
	}


	//현재 제거되는 UPrimitiveComponent의 자식 까지 모두 삭제

}
UPrimitiveComponent* CScene::GetPrimitiveComponent(int uuid) const
{
	int actorCount = SceneActors.size();
	TArray<UPrimitiveComponent*> renderComponents;
	GetPrimitiveComponentsInScene(renderComponents);
	for(UPrimitiveComponent* primitive : renderComponents)
	{
		if(primitive->GetUUID() == uuid)
		{
			return primitive;
		}
	}
	return nullptr;
}

void CScene::RenderScene()
{
	SceneActorSort();
	TArray<UPrimitiveComponent*> renderComponents;
	GetPrimitiveComponentsInScene(renderComponents);

	FObjectPicking pickingData;
	pickingData.Pick = CEngine::gpCEngine->GetPickID();

	for(UPrimitiveComponent* primitive : renderComponents)
	{
		uint32 uuid = primitive->GetUUID();
		pickingData.ObjectID = uuid;
		D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),CEngine::gpCEngine->GetPickingCBuffer(),pickingData);
		primitive->UpdateConstantBuffer();
		primitive->Render();
	}
}

void CScene::RenderScenePSO(CPipelineStateObject* pso)
{
	SceneActorSort();
	TArray<UPrimitiveComponent*> renderComponents;
	GetPrimitiveComponentsInScene(renderComponents);

	FObjectPicking pickingData;
	pickingData.Pick = CEngine::gpCEngine->GetPickID();
	pso->SetRenderState();

	for(UPrimitiveComponent* primitive : renderComponents)
	{
		uint32 uuid = primitive->GetUUID();
		pickingData.ObjectID = uuid;
		D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),CEngine::gpCEngine->GetPickingCBuffer(),pickingData);
		primitive->UpdateConstantBuffer();
		primitive->Render(false);
	}
} 

void CScene::RenderScenePickedOutliner(CPipelineStateObject* pso)
{
	 
	FObjectPicking pickingData;
	pickingData.Pick = CEngine::gpCEngine->GetPickID(); 

 	UPrimitiveComponent* primitive = CEngine::gpCEngine->GetPickedPrimitive();
	pso->SetRenderState();
	if(primitive != nullptr)
	{
		uint32 uuid = primitive->GetUUID();
		pickingData.ObjectID = uuid;
		D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),CEngine::gpCEngine->GetPickingCBuffer(),pickingData);
		FVector initScale =primitive->GetRelativeScale3D();
		primitive->SetRelativeScale3D( initScale * 1.1f );
		primitive->UpdateConstantBuffer(); 
		primitive->Render(false);
		primitive->SetRelativeScale3D(initScale);
	}
}	
const AActor*const* CScene::GetActorsArray(int& count)
{
	SceneActorSort();
	count = SceneActors.size();
	return SceneActors.data();
}
void CScene::SceneActorSort()
{
	//빈공간이 있으면 앞으로 땡겨주는 작업
	int actorArrayCount = SceneActors.size();
	int sortCount=0;
	for(int i=0;i<actorArrayCount;i++)
	{
		if(SceneActors[i] == nullptr)
		{
			sortCount++;
		}
		else
		{
			if(sortCount > 0)
			{
				SceneActors[i - sortCount] = SceneActors[i];
				SceneActors[i] = nullptr;
			}
		}
	}
	SceneActors.resize(SceneActors.size() - sortCount);
}
void CScene::GetPrimitiveComponentsInScene(TArray<UPrimitiveComponent*>& renderComonents)const
{
	for(AActor* actor : SceneActors)
	{
		//활성화 된 PrimitiveComponent만 가져오기
		if(actor != nullptr)
		{
			actor->GetPrimitiveComponents(renderComonents);
		}
	}
}