#include "UClass.h"

UClass * UClass::GetPrivateStaticClass(FString className,UClass* (*parentStaticClass)())
{
    UClass* parentClass = nullptr;
    if(parentStaticClass)
    {
        parentClass = (*parentStaticClass)();
    }

    UClass* newClass = new UClass("className",parentClass);

    return newClass;
}
