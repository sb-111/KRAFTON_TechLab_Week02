#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"\

class USphereComponent: public UPrimitiveComponent
{
public:
	USphereComponent();

	//void UpdateConstantBuffer() override;
	//void Render() override;

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::USphereComponent,
				UPrimitiveComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
private:
};