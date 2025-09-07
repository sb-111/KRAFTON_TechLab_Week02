#pragma once
#include "UPrimitiveComponent.h"
#include "GeometryVertexBufferManager.h"\

class USphereComponent: public UPrimitiveComponent
{
public:
	USphereComponent();

	void UpdateConstantBuffer() override;
	void Render() override;

private:
};