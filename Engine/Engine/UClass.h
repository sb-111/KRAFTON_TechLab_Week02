#pragma once
#include "Typedef.h"
#include "EComponentType.h"

class UClass
{
public:
	UClass(EComponentType eType, UClass* parentClass)
		: EType(eType),
		ParentClass(parentClass)
	{
		switch(EType)
		{
		case EComponentType::USceneComponent:
		Name = "USceneComponent";
		break;
		case EComponentType::UCamera:
		Name = "UCamera";
		break;
		case EComponentType::UActorComponent:
		Name = "UActorComponent";
		break;
		case EComponentType::UCubeComponent:
		Name = "UCubeComponent";
		break;
		case EComponentType::USphereComponent:
		Name = "USphereComponent";
		break;
		case EComponentType::UPlaneComponent:
		Name = "UPlaneComonent";
		break;
		case EComponentType::Other:
		Name = "Other";
		break;
		default:
		Name = "Other";
		break;
		}
	}

	~UClass() = default;

	static UClass* GetPrivateStaticClass(EComponentType eType,UClass* (*parentStaticClass)());

	UClass* GetParentClass() const
	{
		return ParentClass;
	}

	EComponentType GetEType() const
	{
		return EType;
	}

	FString GetName() const
	{
		return Name;
	}
private:
	FString Name;
	UClass* ParentClass;
	EComponentType EType;
};