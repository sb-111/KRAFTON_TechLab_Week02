#include "GeometryVertexBufferManager.h"

#include <string>
#include <fstream>
#include <sstream> 

const int GeometryVertexBufferManager::SphereMeshID = 1;
const int GeometryVertexBufferManager::CubeMeshID =2;
const int GeometryVertexBufferManager::PlaneMeshID= 3;
const int GeometryVertexBufferManager::AxisGizmoMeshID = 4;
const int GeometryVertexBufferManager::ArrowGizmoMeshID = 5;
const int GeometryVertexBufferManager::ScaleGizmoMeshID = 6;
const int GeometryVertexBufferManager::RotationGizmoMeshID = 7;

GeometryVertexBufferManager* GeometryVertexBufferManager::Ins = nullptr;

FVertex sphere_vertices[] =
{
	// 상단 극점 (Top pole)
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{0.866025f,0.000000f,0.500000f},{0.933013f,0.500000f,0.750000f,1.0f}},
	{{0.433013f,-0.750000f,0.500000f},{0.716506f,0.125000f,0.750000f,1.0f}},
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{0.433013f,0.750000f,0.500000f},{0.716506f,0.875000f,0.750000f,1.0f}},
	{{0.866025f,0.000000f,0.500000f},{0.933013f,0.500000f,0.750000f,1.0f}},
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{-0.433013f,0.750000f,0.500000f},{0.283494f,0.875000f,0.750000f,1.0f}},
	{{0.433013f,0.750000f,0.500000f},{0.716506f,0.875000f,0.750000f,1.0f}},
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{-0.866025f,0.000000f,0.500000f},{0.066987f,0.500000f,0.750000f,1.0f}},
	{{-0.433013f,0.750000f,0.500000f},{0.283494f,0.875000f,0.750000f,1.0f}},
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{-0.433013f,-0.750000f,0.500000f},{0.283494f,0.125000f,0.750000f,1.0f}},
	{{-0.866025f,0.000000f,0.500000f},{0.066987f,0.500000f,0.750000f,1.0f}},
	{{0.000000f,0.000000f,1.000000f},{0.500000f,0.500000f,1.000000f,1.0f}},
	{{0.433013f,-0.750000f,0.500000f},{0.716506f,0.125000f,0.750000f,1.0f}},
	{{-0.433013f,-0.750000f,0.500000f},{0.283494f,0.125000f,0.750000f,1.0f}},

	// 중간 부분 (Middle band)
	{{0.866025f,0.000000f,0.500000f},{0.933013f,0.500000f,0.750000f,1.0f}},
	{{0.866025f,0.000000f,-0.500000f},{0.933013f,0.500000f,0.250000f,1.0f}},
	{{0.433013f,-0.750000f,0.500000f},{0.716506f,0.125000f,0.750000f,1.0f}},
	{{0.866025f,0.000000f,-0.500000f},{0.933013f,0.500000f,0.250000f,1.0f}},
	{{0.433013f,-0.750000f,-0.500000f},{0.716506f,0.125000f,0.250000f,1.0f}},
	{{0.433013f,-0.750000f,0.500000f},{0.716506f,0.125000f,0.750000f,1.0f}},
	{{0.433013f,0.750000f,0.500000f},{0.716506f,0.875000f,0.750000f,1.0f}},
	{{0.433013f,0.750000f,-0.500000f},{0.716506f,0.875000f,0.250000f,1.0f}},
	{{0.866025f,0.000000f,0.500000f},{0.933013f,0.500000f,0.750000f,1.0f}},
	{{0.433013f,0.750000f,-0.500000f},{0.716506f,0.875000f,0.250000f,1.0f}},
	{{0.866025f,0.000000f,-0.500000f},{0.933013f,0.500000f,0.250000f,1.0f}},
	{{0.866025f,0.000000f,0.500000f},{0.933013f,0.500000f,0.750000f,1.0f}},
	{{-0.433013f,0.750000f,0.500000f},{0.283494f,0.875000f,0.750000f,1.0f}},
	{{-0.433013f,0.750000f,-0.500000f},{0.283494f,0.875000f,0.250000f,1.0f}},
	{{0.433013f,0.750000f,0.500000f},{0.716506f,0.875000f,0.750000f,1.0f}},
	{{-0.433013f,0.750000f,-0.500000f},{0.283494f,0.875000f,0.250000f,1.0f}},
	{{0.433013f,0.750000f,-0.500000f},{0.716506f,0.875000f,0.250000f,1.0f}},
	{{0.433013f,0.750000f,0.500000f},{0.716506f,0.875000f,0.750000f,1.0f}},
	{{-0.866025f,0.000000f,0.500000f},{0.066987f,0.500000f,0.750000f,1.0f}},
	{{-0.866025f,0.000000f,-0.500000f},{0.066987f,0.500000f,0.250000f,1.0f}},
	{{-0.433013f,0.750000f,0.500000f},{0.283494f,0.875000f,0.750000f,1.0f}},
	{{-0.866025f,0.000000f,-0.500000f},{0.066987f,0.500000f,0.250000f,1.0f}},
	{{-0.433013f,0.750000f,-0.500000f},{0.283494f,0.875000f,0.250000f,1.0f}},
	{{-0.433013f,0.750000f,0.500000f},{0.283494f,0.875000f,0.750000f,1.0f}},
	{{-0.433013f,-0.750000f,0.500000f},{0.283494f,0.125000f,0.750000f,1.0f}},
	{{-0.433013f,-0.750000f,-0.500000f},{0.283494f,0.125000f,0.250000f,1.0f}},
	{{-0.866025f,0.000000f,0.500000f},{0.066987f,0.500000f,0.750000f,1.0f}},
	{{-0.433013f,-0.750000f,-0.500000f},{0.283494f,0.125000f,0.250000f,1.0f}},
	{{-0.866025f,0.000000f,-0.500000f},{0.066987f,0.500000f,0.250000f,1.0f}},
	{{-0.866025f,0.000000f,0.500000f},{0.066987f,0.500000f,0.750000f,1.0f}},
	{{0.433013f,-0.750000f,0.500000f},{0.716506f,0.125000f,0.750000f,1.0f}},
	{{0.433013f,-0.750000f,-0.500000f},{0.716506f,0.125000f,0.250000f,1.0f}},
	{{-0.433013f,-0.750000f,0.500000f},{0.283494f,0.125000f,0.750000f,1.0f}},
	{{0.433013f,-0.750000f,-0.500000f},{0.716506f,0.125000f,0.250000f,1.0f}},
	{{-0.433013f,-0.750000f,-0.500000f},{0.283494f,0.125000f,0.250000f,1.0f}},
	{{-0.433013f,-0.750000f,0.500000f},{0.283494f,0.125000f,0.750000f,1.0f}},

	// 하단 극점 (Bottom pole)
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{0.433013f,-0.750000f,-0.500000f},{0.716506f,0.125000f,0.250000f,1.0f}},
	{{0.866025f,0.000000f,-0.500000f},{0.933013f,0.500000f,0.250000f,1.0f}},
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{0.866025f,0.000000f,-0.500000f},{0.933013f,0.500000f,0.250000f,1.0f}},
	{{0.433013f,0.750000f,-0.500000f},{0.716506f,0.875000f,0.250000f,1.0f}},
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{0.433013f,0.750000f,-0.500000f},{0.716506f,0.875000f,0.250000f,1.0f}},
	{{-0.433013f,0.750000f,-0.500000f},{0.283494f,0.875000f,0.250000f,1.0f}},
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{-0.433013f,0.750000f,-0.500000f},{0.283494f,0.875000f,0.250000f,1.0f}},
	{{-0.866025f,0.000000f,-0.500000f},{0.066987f,0.500000f,0.250000f,1.0f}},
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{-0.866025f,0.000000f,-0.500000f},{0.066987f,0.500000f,0.250000f,1.0f}},
	{{-0.433013f,-0.750000f,-0.500000f},{0.283494f,0.125000f,0.250000f,1.0f}},
	{{0.000000f,0.000000f,-1.000000f},{0.500000f,0.500000f,0.000000f,1.0f}},
	{{-0.433013f,-0.750000f,-0.500000f},{0.283494f,0.125000f,0.250000f,1.0f}},
	{{0.433013f,-0.750000f,-0.500000f},{0.716506f,0.125000f,0.250000f,1.0f}},
};

FVertex triangle_vertices[] =
{
	{{0.0f,1.0f,0.0f},{1.0f,0.0f,0.0f,1.0f}}, // Top vertex (red)
	{{1.0f,-1.0f,0.0f},{0.0f,1.0f,0.0f,1.0f}}, // Bottom-right vertex (green).
	{{-1.0f,-1.0f,0.0f},{0.0f,0.0f,1.0f,1.0f}}  // Bottom-left vertex (blue)
};

//TODO d
FVertex cube_vertices[] =
{
	// +X (Right, red)
	{{+1,-1,-1},{1,0,0,1}},{{+1,+1,-1},{1,0,0,1}},{{+1,+1,+1},{1,0,0,1}},
	{{+1,-1,-1},{1,0,0,1}},{{+1,+1,+1},{1,0,0,1}},{{+1,-1,+1},{1,0,0,1}},

	// -X (Left, green)
	{{-1,-1,+1},{0,1,0,1}},{{-1,+1,+1},{0,1,0,1}},{{-1,+1,-1},{0,1,0,1}},
	{{-1,-1,+1},{0,1,0,1}},{{-1,+1,-1},{0,1,0,1}},{{-1,-1,-1},{0,1,0,1}},

	// +Y (Top, blue)
	{{-1,+1,-1},{0,0,1,1}},{{-1,+1,+1},{0,0,1,1}},{{+1,+1,+1},{0,0,1,1}},
	{{-1,+1,-1},{0,0,1,1}},{{+1,+1,+1},{0,0,1,1}},{{+1,+1,-1},{0,0,1,1}},

	// -Y (Bottom, yellow)
	{{-1,-1,+1},{1,1,0,1}},{{-1,-1,-1},{1,1,0,1}},{{+1,-1,-1},{1,1,0,1}},
	{{-1,-1,+1},{1,1,0,1}},{{+1,-1,-1},{1,1,0,1}},{{+1,-1,+1},{1,1,0,1}},

	// +Z (Front, magenta)
	{{-1,-1,+1},{1,0,1,1}},{{+1,-1,+1},{1,0,1,1}},{{+1,+1,+1},{1,0,1,1}},
	{{-1,-1,+1},{1,0,1,1}},{{+1,+1,+1},{1,0,1,1}},{{-1,+1,+1},{1,0,1,1}},

	// -Z (Back, cyan)
	{{+1,-1,-1},{0,1,1,1}},{{-1,-1,-1},{0,1,1,1}},{{-1,+1,-1},{0,1,1,1}},
	{{+1,-1,-1},{0,1,1,1}},{{-1,+1,-1},{0,1,1,1}},{{+1,+1,-1},{0,1,1,1}},
};

// XZ 평면에 위치하고 정점 순서가 시계 방향(CW)인 사각형 평면
FVertex plane_vertices[] =
{
	// 첫 번째 삼각형 (시계 방향)
	{{-1.0f,0.0f,-1.0f},{1.0f,1.0f,1.0f,1.0f}}, // 좌측 후면 (Left-Back)
	{{1.0f,0.0f,1.0f},{1.0f,1.0f,1.0f,1.0f}}, // 우측 전면 (Right-Front)
	{{1.0f,0.0f,-1.0f},{1.0f,1.0f,1.0f,1.0f}}, // 우측 후면 (Right-Back)

	// 두 번째 삼각형 (시계 방향)
	{{-1.0f,0.0f,-1.0f},{1.0f,1.0f,1.0f,1.0f}}, // 좌측 후면 (Left-Back)
	{{-1.0f,0.0f,1.0f},{1.0f,1.0f,1.0f,1.0f}}, // 좌측 전면 (Left-Front)
	{{1.0f,0.0f,1.0f},{1.0f,1.0f,1.0f,1.0f}}  // 우측 전면 (Right-Front)
};

FVertex axis_vertices[] =
{
	{{0,0,0},{1, 0, 0, 1}},{{10.0f, 0,0},{1,0,0,1}},		// X
	{{0,0,0},{0, 1, 0, 1}},{{0,10.0f,0}, {0,1,0,1}},		// Y
	{{0,0,0},{0, 0, 1, 1}},{{0,0,10.0f}, {0,0,1,1}}		// Z
};

TArray<FVertex> ScaleArrow_Vertices = {};
TArray<FVertex> RotationArrow_Vertices = {};

FVertex TranslateArrow_Vertices[] =
{
	// ===== Z축 화살표 =====
	// 막대기 (직육면체, z축으로 0~1 구간)
	{{-0.1f,-0.1f,0.0f},{0,0,1,1}},
	{{-0.1f,0.1f,0.0f},{0,0,1,1}},
	{{0.1f,0.1f,0.0f},{0,0,1,1}},
	{{0.1f,-0.1f,0.0f},{0,0,1,1}},

	{{-0.1f,-0.1f,0.7f},{0,0,1,1}},
	{{-0.1f,0.1f,0.7f},{0,0,1,1}},
	{{0.1f,0.1f,0.7f},{0,0,1,1}},
	{{0.1f,-0.1f,0.7f},{0,0,1,1}},

	// 화살촉 (피라미드)
	{{0.0f,0.0f,1.0f},{0,0,1,1}}, // tip
	{{-0.2f,-0.2f,0.7f},{0,0,1,1}},
	{{-0.2f,0.2f,0.7f},{0,0,1,1}},
	{{0.2f,0.2f,0.7f},{0,0,1,1}},
	{{0.2f,-0.2f,0.7f},{0,0,1,1}},
};

uint32_t TranslateArrow_Indices[] =
{
	// ===== Z축 =====
	0,1,2,0,2,3,
	0,4,5,0,5,1,
	1,5,6,1,6,2,
	2,6,7,2,7,3,
	3,7,4,3,4,0,

	9,10,11,9,11,12,
	8,10,9,
	8,11,10,
	8,12,11,
	8,9,12,
};
//FVertex ScaleArrow_Vertices[] =
//{
//
//}
//FVertex RotationCircle_Vertices[] =
//{
//
//}

void GeometryVertexBufferManager::LoadMeshes()
{
	MeshMap[SphereMeshID] = new CMesh(sphere_vertices,sizeof(sphere_vertices) / sizeof(FVertex));
	MeshMap[CubeMeshID] = new CMesh(cube_vertices,sizeof(cube_vertices) / sizeof(FVertex));
	MeshMap[PlaneMeshID] = new CMesh(plane_vertices,sizeof(plane_vertices) / sizeof(FVertex));
	MeshMap[AxisGizmoMeshID] = new CMesh(axis_vertices,sizeof(axis_vertices) / sizeof(FVertex));
	MeshMap[ArrowGizmoMeshID] = new CMesh(TranslateArrow_Vertices,sizeof(TranslateArrow_Vertices) / sizeof(FVertex),
	TranslateArrow_Indices, sizeof(TranslateArrow_Indices) / sizeof(uint32));

	ObjLoad(".\\gizmo\\SM_ScaleHandle.OBJ",ScaleArrow_Vertices);
	MeshMap[ScaleGizmoMeshID] = new CMesh(ScaleArrow_Vertices.data(),ScaleArrow_Vertices.size());

	ObjLoad(".\\gizmo\\SM_RotationHandle.OBJ",RotationArrow_Vertices);
	MeshMap[RotationGizmoMeshID] = new CMesh(RotationArrow_Vertices.data(),RotationArrow_Vertices.size());
}
void GeometryVertexBufferManager::Release()
{
	delete MeshMap[SphereMeshID];
	delete MeshMap[CubeMeshID];
	delete MeshMap[PlaneMeshID];
	delete MeshMap[AxisGizmoMeshID];
	delete MeshMap[ArrowGizmoMeshID];
	//delete MeshMap[ScaleGizmoMeshID];
	//delete MeshMap[RotationGizmoMeshID];

	MeshMap.clear();
}

///v 109.999992 -7.000001 -6.999998
void GeometryVertexBufferManager::ObjLoad(const std::string& path, TArray<FVertex>& out)
{
	std::ifstream in(path);
	
	out.clear(); 

	out.reserve(100);

	std::string line;

	FVector maxVector = FVector(FLT_MIN,FLT_MIN,FLT_MIN);
	FVector minVector = FVector(FLT_MAX,FLT_MAX,FLT_MAX); 

	while(std::getline(in,line))
	{
		if(line[0] != 'v') continue;
	
		// v 이후부터 파싱
		std::istringstream ss(line.substr(1));

		FVertex v{};
		ss >> v.position.X >> v.position.Y >> v.position.Z;
		
		if(ss)
		{
			maxVector.X = maxVector.X < v.position.X ? v.position.X : maxVector.X;
			minVector.X = minVector.X > v.position.X ? v.position.X : minVector.X;
			maxVector.Y = maxVector.Y < v.position.Y ? v.position.Y : maxVector.Y;
			minVector.Y = minVector.Y > v.position.Y ? v.position.Y : minVector.Y;
			maxVector.Z = maxVector.Z < v.position.Z ? v.position.Z : maxVector.Z;
			minVector.Z = minVector.Z > v.position.Z ? v.position.Z : minVector.Z;

			out.push_back(v);
		} 
	} 
	FVector center{
		(minVector.X + maxVector.X) * 0.5f,
		(minVector.Y + maxVector.Y) * 0.5f,
		(minVector.Z + maxVector.Z) * 0.5f
	};

	// 반크기(half extent)
	FVector half{
		(maxVector.X - minVector.X) * 0.5f,
		(maxVector.Y - minVector.Y) * 0.5f,
		(maxVector.Z - minVector.Z) * 0.5f
	};

	float uniform;
	if(half.X < half.Y)
	{
		uniform =  half.Y < half.Z  ? half.Z : half.Y;
	}
	else
	{
		uniform = half.X < half.Z  ? half.Z : half.X;	
	}
	
	for(int i = 0; i < out.size(); i++)
	{
		out[i].position.X = (out[i].position.X - center.X )/uniform ;
		out[i].position.Y = (out[i].position.Y - center.Y) / uniform;
		out[i].position.Z = (out[i].position.Z - center.Y) / uniform;
	}
}