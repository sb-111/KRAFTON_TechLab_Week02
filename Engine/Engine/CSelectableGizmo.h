#pragma once
#include "CGizmo.h"
#include "D3DUtil.h"
#include "PipelineStateObject.h"
#include "USceneComponent.h"

enum class EAxis
{
	X,Y,Z
};
class CSelectableGizmo : public CGizmo
{
public:
	
private:
	uint32 MousePickID;
	uint32 ArrayIdx;
	EAxis Axis;
	static TArray<CSelectableGizmo*> GUSelectableGizmo;

public:
	CSelectableGizmo() = delete;
	CSelectableGizmo(CMesh* pMesh, CPipelineStateObject* pso,EAxis axis): CGizmo(pMesh, pso)
	{
		static uint32 SelectableGizmoIdx = 0xffffffff;
		MousePickID = SelectableGizmoIdx--;
		ArrayIdx = GUSelectableGizmoPush(this);
		Axis = axis;
	}
	virtual ~CSelectableGizmo() override
	{
		GUSelectableGizmoPop(ArrayIdx);
	}

	void SetTransformGizmoX(USceneComponent* component);
	void SetTransformGizmoY(USceneComponent* component);
	void SetTransformGizmoZ(USceneComponent* component);
	EAxis GetAxis()
	{
		return Axis;
	}
	virtual void Render() override;
	virtual void RenderPSO(CPipelineStateObject* pso) override;
	
	uint32 GetMousePickID()
	{
		return MousePickID;
	}

	static CSelectableGizmo* FindGizmo(uint32 pickID)
	{
		for(CSelectableGizmo* object : GUSelectableGizmo)
		{
			if(object != nullptr && object->MousePickID == pickID)
			{
				return object;
			}
		}
		return nullptr;
	}
private:
	static uint32 GUSelectableGizmoPush(CSelectableGizmo* selectableGizmo)
	{
		int uObjCount = GUSelectableGizmo.size();

		for(int i=0;i<uObjCount;i++)
		{
			if(GUSelectableGizmo[i] == nullptr)
			{
				GUSelectableGizmo[i] = selectableGizmo;
				return i;
			}
		}

		GUSelectableGizmo.push_back(selectableGizmo);
		return uObjCount;
	}

	static void GUSelectableGizmoPop(uint32 idx)
	{
		GUSelectableGizmo[idx] = nullptr;
	}

};