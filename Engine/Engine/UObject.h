#pragma once
#include "Typedef.h"
#include "UClass.h"
#include "EComponentType.h"
class UObject {
private:
	uint32 UUID;
	uint32 InternalIndex; // Index of GUObjectArray
protected:
	UClass* ClassPrivate; // 해당 타입의 UClass 싱글톤이 저장됨. 따라서, 소멸자에서 delete하면 안됨.

	static TArray<UObject*> GUObjectArray;
	static uint32 UObjectCount;
protected: // public 고민
	UObject() 
	{
		static int CurUUID = 1;
		UUID = CurUUID++;
		InternalIndex = UObjectArrayPush(this);
		UObjectCount++;
		//ClassPrivate = StaticClass();
	}
	virtual ~UObject() 
	{
		UOBjectArrayPop(InternalIndex);
		UObjectCount--;
		//delete ClassPrivate;
	}
public:
	uint32 GetUUID()
	{
		return UUID;
	}

	static UObject* FindObject(uint32 uuid)
	{
		for(UObject* object : GUObjectArray)
		{
			if(object != nullptr && object->UUID == uuid)
			{
				return object;
			}
		}
		return nullptr;
	}

	UClass* GetClass() const
	{
		return ClassPrivate;
	}

	void SetClass(UClass* uClass)
	{
		ClassPrivate = uClass;
	}

	static uint32 GetUObjectCount()
	{
		return UObjectCount;
	}

	bool IsA(const UClass* someClass) const
	{
		if(someClass == nullptr)
		{
			return false;
		}

		const UClass* thisClass = GetClass();
		while(thisClass)
		{
			if(thisClass == someClass)
			{
				return true;
			}
			thisClass = thisClass->GetParentClass();
		}
		return false;
	}

	static UClass* StaticClass()
	{
		static UClass* Singleton = nullptr;
		if(!Singleton)
		{
			Singleton = UClass::GetPrivateStaticClass(
				EComponentType::UObject,
				nullptr); // UClass* (*RegisterNativeClass)()
		}
		return Singleton;
	}

private:
	static uint32 UObjectArrayPush(UObject* uobject)
	{
		int uObjCount = GUObjectArray.size();

		for(int i=0;i<uObjCount;i++)
		{
			if(GUObjectArray[i] == nullptr)
			{
				GUObjectArray[i] = uobject;
				return i;
			}
		}

		GUObjectArray.push_back(uobject);
		return uObjCount;
	}

	static void UOBjectArrayPop(uint32 idx)
	{
		GUObjectArray[idx] = nullptr;
	}
	
}; 