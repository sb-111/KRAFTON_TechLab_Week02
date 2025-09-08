#pragma once
//#include "UGeometry.h"
#include "D3DUtil.h"
#include "CMesh.h"
#include "Typedef.h"

class GeometryVertexBufferManager
{
public:
	const static int SphereMeshID;
	const static int CubeMeshID;
	const static int PlaneMeshID;
	const static int AxisGizmoMeshID;
	const static int ArrowGizmoMeshID;

	TMap<int,CMesh*> MeshMap;

public:

	static GeometryVertexBufferManager* Ins;
	void LoadMeshes();
	void Release();

	CMesh* GetMesh(int meshID) const
	{
		return MeshMap.at(meshID);
	}
};