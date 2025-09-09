#pragma once
#include "FMatrix.h"
#include "FVector.h"

struct FModelCBuffer
{
	FMatrix Model; 
};
struct FConstants
{
	FVector Offset;
	float Radius;  
};
struct FGizmoColorCBuffer
{
	FVector4 Color;
};

struct FObjectPicking
{
	int Pick;
	int ObjectID; 
	int Padding[2]; 
};

struct FCommonConstantBuffer
{
	FMatrix View;
	FMatrix Perspective;
};

struct FGridConstBuffer
{
	FVector4 CamPos;
};