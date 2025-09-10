#pragma once
#include "UActorComponent.h"
#include "FVector.h"
#include "FMatrix.h"
#include "Typedef.h"
#include "D3DUtil.h"
#include "FQuaternion.h"
class USceneComponent : public UActorComponent
{
public:
	USceneComponent();
	//USceneComponent(AActor* owner);
	virtual ~USceneComponent();
  
	void AttachToComponent(USceneComponent* parent); // 부모 컴포넌트에 나의 컴포넌트 부착
	
	void SetRelativeLocation(FVector relativeLocation);
	void SetEuler(const FVector& eulerDegree);
	void AddRotationAxisDegree(const FVector& axis,const float degree);
	void SetRotation(FQuaternion quaternion);
	void SetRelativeScale3D(FVector relativeScale3D);

	const FVector& GetRelativeLocation()const;
	const FQuaternion& GetRelativeQuaternion()const;
	const FVector& GetRelativeEulerDegree();
	const FVector& GetRelativeScale3D()const;

	const FVector& GetUp();
	const FVector& GetForward();
	const FVector& GetRight();

	FVector GetWorldLocation();
	FVector GetWorldRotation();
	FVector GetWorldScale3D();
	FMatrix GetModelMatrix();
	void UpdateModelMatrixAndAxis();

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::USceneComponent,
				UActorComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
private:
	FVector RelativeLocation = FVector::ZERO;
	FQuaternion RelativeRotation = FQuaternion::Identity;
	FVector RelativeScale3D = FVector::ONE;
	FVector Right = FVector::RIGHT;
	FVector Up = FVector::UP;
	FVector Forward = FVector::FRONT;
	FMatrix ModelMatrix; 
	bool bIsDirty = true;
protected:
	// Component간의 계층 구조를 위한 멤버들
	USceneComponent* ParentComponent; // nullptr이면 해당 컴포넌트가 루트
	TArray<USceneComponent*> ChildComponents; 


//public:
//	//test용 후에 renderer로 옮겨야함
//	ID3D11Buffer* TransformCBuffer;
};