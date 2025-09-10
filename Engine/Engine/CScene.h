#pragma once

// 아래 것들은 나중에 삭제 예정
#include "UObject.h"
#include "AActor.h"
#include "Typedef.h"
#include "FConstant.h"
#include "UPrimitiveComponent.h"
#include "PipelineStateObject.h"
#include "FObjectFactory.h"

class CScene
{
public:
private:
	TArray<AActor*> SceneActors;
public:
	
	void ClearScene();

	template <typename T>
	AActor* CreateActor()
	{
		static_assert(std::is_base_of<USceneComponent,T>::value,
				  "CreateActor Failed. T must be derived from UPrimitive");
		AActor* actor = new AActor();
		actor->SetRootComponent(FObjectFactory::ConstructUSceneComponent<T>());
		SceneActors.push_back(actor);
		return actor;
	}
	AActor* TestCreateCube();
	AActor* TestCreateSphere();
	AActor* TestCreateTestParent();
	void DestroySceneComponent(UPrimitiveComponent* primitive);
	UPrimitiveComponent* GetPrimitiveComponent(int uuid) const;

	void RenderScene();
	void RenderScenePSO(CPipelineStateObject* pso);
	void RenderScenePickedOutliner(CPipelineStateObject* pso);

	const AActor*const* GetActorsArray(int& count);
	
private:
	void SceneActorSort();
	void GetPrimitiveComponentsInScene(TArray<UPrimitiveComponent*>& renderComonents) const;
};
 