#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"
class UPlaneComponent: public UPrimitiveComponent
{
public:
	UPlaneComponent();

	void UpdateConstantBuffer() override;
	void Render() override;
};