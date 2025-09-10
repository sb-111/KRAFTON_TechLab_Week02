#pragma once
#include "UObject.h"

class FObjectFactory
{
public:
	template <typename T>
	static UObject* ConstructObject()
	{
		UObject* uObject = new T();
		//UObject->ClassPriavte = T::StaticClass();
		uObject->SetClass(T::StaticClass());

		return uObject;
	}

	template <typename T>
	static USceneComponent* ConstructUSceneComponent()
	{
		USceneComponent* uSceneComponent = new T();
		//uSceneComponent->ClassPrivate = T::StaticClass();
		uSceneComponent->SetClass(T::StaticClass());

		return uSceneComponent;
	}
};

