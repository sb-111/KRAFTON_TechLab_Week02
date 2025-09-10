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
	const static int ScaleGizmoMeshID;
	const static int RotationGizmoMeshID;

	TMap<int,CMesh*> MeshMap;

	void ObjLoad(const std::string& path, TArray<FVertex>& out);
public:

	static GeometryVertexBufferManager* Ins;
	void LoadMeshes();
	void Release();

	CMesh* GetMesh(int meshID) const
	{
		return MeshMap.at(meshID);
	}
};