#include "UClass.h"
#include "EComponentType.h"

UClass * UClass::GetPrivateStaticClass(EComponentType eType,UClass* (*parentStaticClass)())
{
    UClass* parentClass = nullptr;
    if(parentStaticClass)
    {
        parentClass = (*parentStaticClass)();
    }

    UClass* newClass = new UClass(eType,parentClass);

    return newClass;
}
