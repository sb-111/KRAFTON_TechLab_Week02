#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"
class UPlaneComponent: public UPrimitiveComponent
{
public:
	UPlaneComponent();

	//void UpdateConstantBuffer() override;
	//void Render() override;

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::UPlaneComponent,
				UPrimitiveComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
};