#pragma once
#include "CGizmo.h"
#include "D3DUtil.h"
#include "PipelineStateObject.h"

class CSelectableGizmo : public CGizmo
{
public:
	
private:
	uint32 MousePickingColor;

public:
	CSelectableGizmo() = delete;
	CSelectableGizmo(CMesh* pMesh, CPipelineStateObject* pso): CGizmo(pMesh, pso)
	{
		static uint32 SelectableGizmoIdx = 0xffffffff;
		MousePickingColor = SelectableGizmoIdx--;

	}


};