#pragma once
#include "Typedef.h"

class UClass
{
public:
	UClass(FString className, UClass* parentClass)
		: Name(className),
		ParentClass(parentClass)
	{}

	~UClass() = default;

	static UClass* GetPrivateStaticClass(FString className,UClass* (*parentStaticClass)());

	UClass* GetParentClass() const
	{
		return ParentClass;
	}
private:
	FString Name;
	UClass* ParentClass;
};