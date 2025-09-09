#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"
class UCubeComponent: public UPrimitiveComponent
{
public:
	UCubeComponent();

	//void Initialize() override;
	void UpdateConstantBuffer() override;

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				"UCubeComponent",
				UPrimitiveComponent::StaticClass); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}
private:
};