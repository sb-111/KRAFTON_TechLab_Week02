#include <algorithm>
#include "AActor.h"

// 루트 컴포넌트 등록 필수
void AActor::SetRootComponent(USceneComponent* rootComponent)
{
	RootComponent = rootComponent;
	rootComponent->SetOwner(this);
	OwnedComponents.push_back(RootComponent);
}
 
void AActor::AddComponent(UActorComponent* component)
{
	if (component == nullptr) return;

	// 소유 컴포넌트 목록에 추가
	OwnedComponents.push_back(component);

	// 소유자 설정
	component->SetOwner(this); 
	
	// USceneComponent* 라면 컴포넌트 계층구조 자동 설정 (루트 컴포넌트에 붙여준다)
	USceneComponent* childComponent = dynamic_cast<USceneComponent*>(component);
	if (childComponent && RootComponent)
	{
		childComponent->AttachToComponent(RootComponent);
	}
}

void AActor::AddComponent(UActorComponent* component, USceneComponent* parent)
{
	if (component == nullptr || parent == nullptr) return;
	
	// 소유 컴포넌트 목록에 추가
	OwnedComponents.push_back(component);

	// 소유자 설정
	component->SetOwner(this);

	// USceneComponent* 라면 컴포넌트 계층구조 자동 설정 (인자로 받은 parent에 붙여준다)
	USceneComponent* childComponent = dynamic_cast<USceneComponent*>(component);
	if (childComponent && parent)
	{
		childComponent->AttachToComponent(parent);
	}
}

void AActor::RemoveComponent(USceneComponent* component)
{
	component->SetOwner(nullptr);
	OwnedComponents.erase(std::remove(OwnedComponents.begin(), OwnedComponents.end(), component), OwnedComponents.end());
}

void AActor::GetPrimitiveComponents(TArray<UPrimitiveComponent*>& inArray)
{
	for(UActorComponent* component: OwnedComponents)
	{
		UPrimitiveComponent* primitiveComponent = dynamic_cast<UPrimitiveComponent*>(component);
		if(primitiveComponent && primitiveComponent->IsActive())
		{
			inArray.push_back(primitiveComponent);
		}
	}
}

//void AActor::RegisterComponent(UActorComponent * newComponent)
//{
//	if(newComponent == nullptr) return;
//
//	// 액터의 컴포넌트 소유 목록에 추가
//	OwnedComponents.push_back(newComponent);
//
//	// 컴포넌트에 소유자(AActor) 추가
//	newComponent->SetOwner(this);
//
//	
//
//}
void AActor::PostInitializeComponents()
{

}
void AActor::BeginPlay()
{

}

void AActor::Tick(float deltaTime)
{
	for (const auto& component : OwnedComponents)
	{
		if (component && !component->IsActive())
		{
			component->DoTick(deltaTime);
		}
	}
}

void AActor::EndPlay()
{

}

USceneComponent* AActor::GetRootComponent() const
{
	return RootComponent; 
}
