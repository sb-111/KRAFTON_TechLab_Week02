#pragma once
#include "UOBject.h"
#include <memory>
class UActorComponent : public UObject
{
	friend class AActor; // AActor는 protected, private 접근 가능하도록

public:
	UActorComponent(): bIsActive(true) 
	{
		//ClassPrivate = StaticClass();
	}
	//UActorComponent(AActor* owner) : OwnerActor(owner), bIsActive(true) {}
	virtual ~UActorComponent() {}

	// ======= 해당 컴포넌트의 Active 상태 관리 ========
	void SetActive(bool active) { bIsActive = active; }
	bool IsActive() { return bIsActive; }
	
	// 해당 컴포넌트의 소유자(AActor) set, get
	virtual AActor* GetOwner() const { return OwnerActor; }
	void SetOwner(AActor* owner)
	{
		OwnerActor = owner;
	}

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::UActorComponent,
				UObject::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
protected:
	// ======== 컴포넌트 생명 주기 ======== 
	virtual void InitializeComponents() {} 
	virtual void BeginPlay() {}
	virtual void Tick(float deltaTime) {}
	virtual void EndPlay() {}
	virtual void DoTick(float deltaTime)
	{
		if (!bIsActive) return;
		Tick(deltaTime);
	}
private:
	AActor* OwnerActor = nullptr; // 컴포넌트에서 AActor에 접근 가능하도록
	bool bIsActive;
};