#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"
class UCubeComponent: public UPrimitiveComponent
{
public:
	UCubeComponent();

	//void Initialize() override;

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::UCubeComponent,
				UPrimitiveComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
private:
};