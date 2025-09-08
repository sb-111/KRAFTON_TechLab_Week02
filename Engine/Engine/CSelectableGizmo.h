#pragma once
#include "D3DUtil.h"
#include "PipelineStateObject.h"

class CSelectableGizmo
{
public:
	
private:
	UINT32 MousePickingColor;

public:
	
	CSelectableGizmo()
	{
		static UINT32 SelectableGizmoIdx = 0xffffffff;
		MousePickingColor = SelectableGizmoIdx--;
	}


};