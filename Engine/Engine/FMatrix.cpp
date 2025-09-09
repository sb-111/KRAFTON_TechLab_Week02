#include "FMatrix.h"

#include "FVector.h" 

#include <cmath>
#include <utility>
#include <cassert>


const FMatrix FMatrix::Identity = { FVector4(1,0,0,0),FVector4(0,1,0,0),FVector4(0,0,1,0),FVector4(0,0,0,1) };

const FQuat FQuat::Identity = FQuat(1,0,0,0);

FMatrix::FMatrix()
{
	M[0][0] = 0.0f; 
	M[1][0] = 0.0f;
	M[2][0] = 0.0f;
	M[3][0] = 0.0f;

	M[0][1] = 0.0f;
	M[1][1] = 0.0f;
	M[2][1] = 0.0f;
	M[3][1] = 0.0f;

	M[0][2] = 0.0f;
	M[1][2] = 0.0f;
	M[2][2] = 0.0f; 
	M[3][2] = 0.0f;

	M[0][3] = 0.0f;
	M[1][3] = 0.0f;
	M[2][3] = 0.0f;
	M[3][3] = 0.0f; 
} 
 
FMatrix::FMatrix(const FVector4& col0,const FVector4& col1,const FVector4& col2,const FVector4& col3)
{
	M[0][0] = col0.X;
	M[1][0] = col0.Y;
	M[2][0] = col0.Z;
	M[3][0] = col0.W;

	M[0][1] = col1.X;
	M[1][1] = col1.Y;
	M[2][1] = col1.Z;
	M[3][1] = col1.W;

	M[0][2] = col2.X;
	M[1][2] = col2.Y;
	M[2][2] = col2.Z; 
	M[3][2] = col2.W;

	M[0][3] = col3.X;
	M[1][3] = col3.Y;
	M[2][3] = col3.Z;
	M[3][3] = col3.W;
}

	// Row-major 4x4 inverse (row-vector 규약)
	bool FMatrix::Inverse(FMatrix& out) const
	{
		const float eps = 1e-8f;

		// 작업용 8x4: [A | I]
		float a[4][8]{};
		for(int r=0;r<4;++r){
			for(int c=0;c<4;++c) a[r][c]   = M[r][c]; // A
			for(int c=0;c<4;++c) a[r][4+c] = (r==c)?1.f:0.f; // I
		}

		// 가우스-조던
		for(int i=0;i<4;++i){
			// pivot 선택 (부분 피벗)
			int piv = i;
			float maxv = std::fabs(a[i][i]);
			for(int r=i+1;r<4;++r){
				float v = std::fabs(a[r][i]);
				if(v>maxv){
					maxv=v; piv=r;
				}
			}
			if(maxv < eps) return false;
			if(piv!=i) std::swap(a[piv],a[i]);

			// pivot=1
			float p = a[i][i];
			for(int c=0;c<8;++c) a[i][c] /= p;

			// 다른 행 0 만들기
			for(int r=0;r<4;++r){
				if(r==i) continue;
				float f = a[r][i];
				if(std::fabs(f) < 1e-12f) continue;
				for(int c=0;c<8;++c) a[r][c] -= f * a[i][c];
			}
		}

		// 우측 I가 A^-1
		for(int r=0;r<4;++r)
			for(int c=0;c<4;++c)
				out.M[r][c] = a[r][4+c];

		return true;
	}//
//bool FMatrix::Inverse(FMatrix& out) const {
//	float eps = 1e-10; 
//	double inv[16];
//	double m[16]; 
//	// FMatrix → 1차원 배열 (row-major 라고 가정)
//	for(int i = 0; i < 4; ++i)
//		for(int j = 0; j < 4; ++j)
//			m[j * 4 + i] = static_cast<double>(M[i][j]);
//
//	inv[0] = m[5] * m[10] * m[15] -
//		m[5] * m[11] * m[14] -
//		m[9] * m[6] * m[15] +
//		m[9] * m[7] * m[14] +
//		m[13] * m[6] * m[11] -
//		m[13] * m[7] * m[10];
//
//	inv[4] = -m[4] * m[10] * m[15] +
//		m[4] * m[11] * m[14] +
//		m[8] * m[6] * m[15] -
//		m[8] * m[7] * m[14] -
//		m[12] * m[6] * m[11] +
//		m[12] * m[7] * m[10];
//
//	inv[8] = m[4] * m[9] * m[15] -
//		m[4] * m[11] * m[13] -
//		m[8] * m[5] * m[15] +
//		m[8] * m[7] * m[13] +
//		m[12] * m[5] * m[11] -
//		m[12] * m[7] * m[9];
//
//	inv[12] = -m[4] * m[9] * m[14] +
//		m[4] * m[10] * m[13] +
//		m[8] * m[5] * m[14] -
//		m[8] * m[6] * m[13] -
//		m[12] * m[5] * m[10] +
//		m[12] * m[6] * m[9];
//
//	inv[1] = -m[1] * m[10] * m[15] +
//		m[1] * m[11] * m[14] +
//		m[9] * m[2] * m[15] -
//		m[9] * m[3] * m[14] -
//		m[13] * m[2] * m[11] +
//		m[13] * m[3] * m[10];
//
//	inv[5] = m[0] * m[10] * m[15] -
//		m[0] * m[11] * m[14] -
//		m[8] * m[2] * m[15] +
//		m[8] * m[3] * m[14] +
//		m[12] * m[2] * m[11] -
//		m[12] * m[3] * m[10];
//
//	inv[9] = -m[0] * m[9] * m[15] +
//		m[0] * m[11] * m[13] +
//		m[8] * m[1] * m[15] -
//		m[8] * m[3] * m[13] -
//		m[12] * m[1] * m[11] +
//		m[12] * m[3] * m[9];
//
//	inv[13] = m[0] * m[9] * m[14] -
//		m[0] * m[10] * m[13] -
//		m[8] * m[1] * m[14] +
//		m[8] * m[2] * m[13] +
//		m[12] * m[1] * m[10] -
//		m[12] * m[2] * m[9];
//
//	inv[2] = m[1] * m[6] * m[15] -
//		m[1] * m[7] * m[14] -
//		m[5] * m[2] * m[15] +
//		m[5] * m[3] * m[14] +
//		m[13] * m[2] * m[7] -
//		m[13] * m[3] * m[6];
//
//	inv[6] = -m[0] * m[6] * m[15] +
//		m[0] * m[7] * m[14] +
//		m[4] * m[2] * m[15] -
//		m[4] * m[3] * m[14] -
//		m[12] * m[2] * m[7] +
//		m[12] * m[3] * m[6];
//
//	inv[10] = m[0] * m[5] * m[15] -
//		m[0] * m[7] * m[13] -
//		m[4] * m[1] * m[15] +
//		m[4] * m[3] * m[13] +
//		m[12] * m[1] * m[7] -
//		m[12] * m[3] * m[5];
//
//	inv[14] = -m[0] * m[5] * m[14] +
//		m[0] * m[6] * m[13] +
//		m[4] * m[1] * m[14] -
//		m[4] * m[2] * m[13] -
//		m[12] * m[1] * m[6] +
//		m[12] * m[2] * m[5];
//
//	inv[3] = -m[1] * m[6] * m[11] +
//		m[1] * m[7] * m[10] +
//		m[5] * m[2] * m[11] -
//		m[5] * m[3] * m[10] -
//		m[9] * m[2] * m[7] +
//		m[9] * m[3] * m[6];
//
//	inv[7] = m[0] * m[6] * m[11] -
//		m[0] * m[7] * m[10] -
//		m[4] * m[2] * m[11] +
//		m[4] * m[3] * m[10] +
//		m[8] * m[2] * m[7] -
//		m[8] * m[3] * m[6];
//
//	inv[11] = -m[0] * m[5] * m[11] +
//		m[0] * m[7] * m[9] +
//		m[4] * m[1] * m[11] -
//		m[4] * m[3] * m[9] -
//		m[8] * m[1] * m[7] +
//		m[8] * m[3] * m[5];
//
//	inv[15] = m[0] * m[5] * m[10] -
//		m[0] * m[6] * m[9] -
//		m[4] * m[1] * m[10] +
//		m[4] * m[2] * m[9] +
//		m[8] * m[1] * m[6] -
//		m[8] * m[2] * m[5];
//
//	double det = m[0] * inv[0] + m[1] * inv[4] + m[2] * inv[8] + m[3] * inv[12];
//	if (std::fabs(det) < eps) return false;
//
//	det = 1.0 / det;
//	for (int i = 0; i < 16; i++)
//		inv[i] *= det;
//	// 1차원 배열 → FMatrix (다시 row-major로 복원)
//	for(int i = 0; i < 4; ++i)
//		for(int j = 0; j < 4; ++j)
//			out.M[i][j] = static_cast<float>(inv[j * 4 + i]);
//
//	return true;
//}

void FMatrix::Transpose()
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = i + 1; j < 4; j++)
		{
			std::swap(M[i][j], M[j][i]);
		}
	}
}  

FMatrix FMatrix::operator+(const FMatrix& rhs) const
{
	FMatrix temp; 
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			temp.M[i][j] = M[i][j] + rhs.M[i][j];
		}
	}
	return temp;
}

FMatrix& FMatrix::operator+=(const FMatrix& rhs)
{
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			M[i][j] += rhs.M[i][j];
		}
	}
	return *this;
}

FMatrix FMatrix::operator-(const FMatrix& rhs) const
{
	FMatrix temp;
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			temp.M[i][j] = M[i][j] - rhs.M[i][j];
		}
	}
	return temp;
}

FMatrix& FMatrix::operator-=(const FMatrix& rhs)
{
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			M[i][j] -= rhs.M[i][j];
		}
	}
	return *this;
}

FMatrix FMatrix::operator*(const FMatrix& rhs) const
{ 
	FMatrix temp;
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			temp.M[i][j] = 0.0f;
			for (int k = 0; k < 4; ++k)
			{
				temp.M[i][j] += M[i][k] * rhs.M[k][j];
			}
		}
	}
	return temp;
}
 


FMatrix FMatrix::operator*(const float rhs) const
{ 
	FMatrix temp;
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			temp.M[i][j] = M[i][j] * rhs;	
		}
	}
	return temp;
}


FMatrix& FMatrix::operator*=(const float rhs)
{  
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			M[i][j] = M[i][j] * rhs;	
		}
	}  
	return *this;
}



FMatrix FMatrix::MakeScaleMatrix(const float scale)
{
	return FMatrix(
		FVector4(scale, 0.0f, 0.0f, 0.0f),
		FVector4(0.0f, scale, 0.0f, 0.0f),
		FVector4(0.0f, 0.0f, scale, 0.0f),
		FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	);
}

FMatrix FMatrix::MakeScaleMatrix(const FVector& scale)
{
	return FMatrix(
		FVector4(scale.X,0.0f,0.0f,0.0f),
		FVector4(0.0f,scale.Y,0.0f,0.0f),
		FVector4(0.0f,0.0f,scale.Z,0.0f),
		FVector4(0.0f,0.0f,0.0f,1.0f)
	);
}


FMatrix FMatrix::MakeScaleMatrix(const float scale0,const float scale1,const  float scale2)
{
	return FMatrix(
		FVector4(scale0,0.0f,0.0f,0.0f),
		FVector4(0.0f,scale1,0.0f,0.0f),
		FVector4(0.0f,0.0f,scale2,0.0f),
		FVector4(0.0f,0.0f,0.0f,1.0f)
	);
}

FMatrix FMatrix::MakeRotationXMatrix(const float degree)
{
	float rad = degree * (PI / 180.0f);
	float c = std::cos(rad);
	float s = std::sin(rad);

	return FMatrix(
		FVector4(1.0f, 0.0f, 0.0f, 0.0f),
		FVector4(0.0f, c, -s, 0.0f),
		FVector4(0.0f, s, c, 0.0f),
		FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	);
}

FMatrix FMatrix::MakeRotationYMatrix(const float degree)
{
	float rad = degree * (PI / 180.0f);
	float c = std::cos(rad);
	float s = std::sin(rad); 

	return FMatrix(
		FVector4(c, 0.0f, s, 0.0f),
		FVector4(0.0f, 1.0f, 0.0f, 0.0f),
		FVector4(-s, 0.0f, c, 0.0f),
		FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	);
}

FMatrix FMatrix::MakeRotationZMatrix(const float degree)
{
	float rad = degree * (PI / 180.0f);
	float c = std::cos(rad);
	float s = std::sin(rad); 

	return FMatrix(
		FVector4(c, -s, 0.0f, 0.0f),
		FVector4(s, c, 0.0f, 0.0f),
		FVector4(0.0f, 0.0f, 1.0f, 0.0f),
		FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	);
}

FMatrix FMatrix::MakeEulerMatrix(const FVector& rotDegree)
{
	return MakeRotationXMatrix(rotDegree.X)*MakeRotationXMatrix(rotDegree.Y)*MakeRotationXMatrix(rotDegree.Z);
}

FMatrix FMatrix::MakeTranslationMatrix(const FVector& tranlation)
{
	return FMatrix(
		FVector4(1.0f,0.0f,0.0f,tranlation.X),
		FVector4(0.0f,1.0f,0.0f,tranlation.Y),
		FVector4(0.0f,0.0f,1.0f,tranlation.Z),
		FVector4(0.0f,0.0f,0.0,1.0f)
	);
}

FMatrix FMatrix::MakeTranslationMatrix(const FVector4& tranlation)
{
	return FMatrix(
		FVector4(1.0f, 0.0f, 0.0f, tranlation.X),
		FVector4(0.0f, 1.0f, 0.0f, tranlation.Y),
		FVector4(0.0f, 0.0f, 1.0f, tranlation.Z),
		FVector4(0.0f, 0.0f, 0.0, 1.0f)
	);
}

FMatrix FMatrix::MakeModelMatrix(const FVector& pos,const FVector& rot,const FVector& scale)
{

	FQuat rotationQuat = FQuat::FromAxisAngle(FVector(1,0,0),rot.X)
		* FQuat::FromAxisAngle(FVector(0,1,0),rot.Y)
		* FQuat::FromAxisAngle(FVector(0,0,1),rot.Z);

	return  MakeScaleMatrix(scale)* rotationQuat.ToRotationMatrix() *MakeTranslationMatrix(pos);
}
FMatrix FMatrix::MakeLookAt(const FVector& eye,const FVector& at,const FVector& up)
{ 
	FVector f = at; f.Normalize();
	FVector r = up.Cross(f); r.Normalize();                // right  = up × forward (LH)
	FVector u = f.Cross(r); u.Normalize();

	FMatrix T_inv(
		FVector4(1, 0, 0, -eye.X),
		FVector4(0, 1, 0, -eye.Y),
		FVector4(0, 0, 1, -eye.Z),
		FVector4(0, 0, 0, 1)
	);
	 
	FMatrix R_inv(
		FVector4(r.X, r.Y, r.Z, 0.0f),   // col0
		FVector4(u.X, u.Y, u.Z, 0.0f),   // col1
		FVector4(f.X, f.Y, f.Z, 0.0f),   // col2
		FVector4(0.0f, 0.0f, 0.0f, 1.0f) // col3 
	);
	FMatrix view = T_inv * R_inv;
	return view;
}

FMatrix FMatrix::MakeLookAtWithoutTranslation(const FVector& at,const FVector& up)
{ 
	FVector f = at; f.Normalize();
	FVector r = up.Cross(f); r.Normalize();                // right  = up × forward (LH)
	FVector u = f.Cross(r); u.Normalize();

	FMatrix T_inv(
		FVector4(1, 0, 0, 0.0f),
		FVector4(0, 1, 0, 0.0f),
		FVector4(0, 0, 1, 0.0f),
		FVector4(0, 0, 0, 1)
	);
	 
	FMatrix R_inv(
		FVector4(r.X, r.Y, r.Z, 0.0f),   // col0
		FVector4(u.X, u.Y, u.Z, 0.0f),   // col1
		FVector4(f.X, f.Y, f.Z, 0.0f),   // col2
		FVector4(0.0f, 0.0f, 0.0f, 1.0f) // col3 
	);
	FMatrix view = T_inv * R_inv;
	return view;
}
   
FMatrix FMatrix::MakePerspectiveMatrix(const float fovy,const float aspect,const float zNear,const float zFar)
{
	const float rad = fovy * (PI / 180.0f);
	const float yScale = 1.0f / std::tan(rad * 0.5f);
	const float xScale = yScale / aspect;
	 
	const float A = zFar / (zFar - zNear);
	const float B = -zNear * A;
	 
	 
	return FMatrix(
		FVector4(xScale, 0.0f, 0.0f, 0.0f),
		FVector4(0.0f, yScale, 0.0f, 0.0f),
		FVector4(0.0f, 0.0f, A, B),
		FVector4(0.0f, 0.0f, 1.0f, 0.0f)
	); 
}
FMatrix FMatrix::MakeOrthographicMatrix(const float left,const float right,const float bottom,const float top,const float zNear,const float zFar)
{
	return FMatrix(
	FVector4(2.0f / (right - left), 0.0f , 0.0f,-(right + left) / (right - left)),
	FVector4(0.0f, 2.0f / (top - bottom), 0.0f, -(top + bottom) / (top - bottom)),
	FVector4(0.0f, 0.0f, -2.0f / (zFar - zNear), -(zFar + zNear) / (zFar - zNear)),
	FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	);

	return FMatrix();
}


#pragma region Legacy 
// x: forward 
// y: right
// z: up
FMatrix FMatrix::L_MakeLookAt(const FVector& eye,const FVector& at,const FVector& up)
{
	// X
	FVector forward = at - eye; 
	forward.Normalize();

	// Y
	FVector right = forward.Cross(up);
	right.Normalize();

	// Z
	FVector upVector = right.Cross(forward);
	upVector.Normalize();

	FMatrix camInvVM
	{
		FVector4(forward.X, right.X, upVector.X, 0.0f),
		FVector4(forward.Y, right.Y, upVector.Y, 0.0f),
		FVector4(forward.Z, right.Z, upVector.Z, 0.0f),
		FVector4(0.0f, 0.0f, 0.0f, 1.0f)
	}; 
	camInvVM.Transpose();

	FMatrix camInvTM
	{
		FVector4(1.0f, 0.0f, 0.0f, 0.0f),
		FVector4(0.0f, 1.0f, 0.0f, 0.0f),
		FVector4(0.0f, 0.0f, 1.0f, 0.0f),
		FVector4(-eye.X, -eye.Y, -eye.Z, 1.0f)
	};

	return camInvTM* camInvVM; 
}

FMatrix FMatrix::L_MakePerspectiveMatrix(const float fovz,const float aspect,const float zNear,const float zFar)
{
	const float sy = 1.0f / std::tan(fovz * 0.5f);
	const float sx = sy / aspect;
	const float q = zFar / (zFar - zNear);
	const float qn = -zNear * q;

	return FMatrix(
		FVector4(q, 0, 0, qn),
		FVector4(0.0f, sy, 0.0f, 0.0f),
		FVector4(0.0f, 0.0f, sx, 0.0f),
		FVector4(1.0f, 0.0f, 0.0f, 0.0f)
	);
} 
#pragma endregion


#pragma region Quat
float FQuat::LengthSquared() const
{
	return W * W + X * X + Y * Y + Z * Z;
}

float FQuat::Length() const {
	return std::sqrt(LengthSquared());
}

void FQuat::Normalize()
{
	float len = Length();

	if(len > 0.0f)
	{
		float inv = 1.0f / len;
		W *= inv; X *= inv; Y *= inv; Z *= inv;
	} else
	{
		W = 0.0f; X = 0.0f; Y = 0.0f; Z = 0.0f;
	} 
}

FQuat FQuat::Conjugate() const
{
	
	return FQuat(W,-X,-Y,-Z);
}

FQuat FQuat::Inverse() const
{
	FQuat inv = Conjugate();
	inv.Normalize();

	return inv;
}
FMatrix FQuat::MakeRotationMatrix(const FVector& axis, float degree)
{
	return FromAxisAngle(axis,degree).ToRotationMatrix(); 
}
FQuat FQuat::FromAxisAngle(const FVector& axis,float degree)
{
	FVector u = axis; 
	u.Normalize();
	
	float half = degree * (PI/180.0f) * 0.5f;
	float s = std::sin(half);
	
	return FQuat(std::cos(half),u.X*s,u.Y*s,u.Z*s);
}
 
FMatrix FQuat::ToRotationMatrix() const
{
	FQuat q = *this;
	q.Normalize(); // 반드시 정규화

	const float xx = q.X*q.X,yy = q.Y*q.Y,zz = q.Z*q.Z;
	const float xy = q.X*q.Y,xz = q.X*q.Z,yz = q.Y*q.Z;
	const float wx = q.W*q.X,wy = q.W*q.Y,wz = q.W*q.Z;

	FMatrix R;
	R.M[0][0] = 1.0f - 2.0f*(yy + zz);
	R.M[0][1] =        2.0f*(xy - wz);
	R.M[0][2] =        2.0f*(xz + wy);
	R.M[0][3] = 0.0f;

	R.M[1][0] =        2.0f*(xy + wz);
	R.M[1][1] = 1.0f - 2.0f*(xx + zz);
	R.M[1][2] =        2.0f*(yz - wx);
	R.M[1][3] = 0.0f;

	R.M[2][0] =        2.0f*(xz - wy);
	R.M[2][1] =        2.0f*(yz + wx);
	R.M[2][2] = 1.0f - 2.0f*(xx + yy);
	R.M[2][3] = 0.0f;

	R.M[3][0] = 0.0f;  R.M[3][1] = 0.0f;  R.M[3][2] = 0.0f;  R.M[3][3] = 1.0f;

	R.Transpose();
	return R;
}

FQuat FQuat::FromRotationMatrix(const FMatrix & R)
{  // R은 순수 회전 3x3이 R.M[0..2][0..2]에 있다고 가정
	float m00 = R.M[0][0],m01 = R.M[0][1],m02 = R.M[0][2];
	float m10 = R.M[1][0],m11 = R.M[1][1],m12 = R.M[1][2];
	float m20 = R.M[2][0],m21 = R.M[2][1],m22 = R.M[2][2];

	float trace = m00 + m11 + m22;
	FQuat q;
	if(trace > 0.0f) {
		float s = std::sqrt(trace + 1.0f) * 2.0f; // s = 4*w
		q.W = 0.25f * s;
		q.X = (m21 - m12) / s;
		q.Y = (m02 - m20) / s;
		q.Z = (m10 - m01) / s;
	} else if(m00 > m11 && m00 > m22) {
		float s = std::sqrt(1.0f + m00 - m11 - m22) * 2.0f; // s = 4*x
		q.W = (m21 - m12) / s;
		q.X = 0.25f * s;
		q.Y = (m01 + m10) / s;
		q.Z = (m02 + m20) / s;
	} else if(m11 > m22) {
		float s = std::sqrt(1.0f + m11 - m00 - m22) * 2.0f; // s = 4*y
		q.W = (m02 - m20) / s;
		q.X = (m01 + m10) / s;
		q.Y = 0.25f * s;
		q.Z = (m12 + m21) / s;
	} else {
		float s = std::sqrt(1.0f + m22 - m00 - m11) * 2.0f; // s = 4*z
		q.W = (m10 - m01) / s;
		q.X = (m02 + m20) / s;
		q.Y = (m12 + m21) / s;
		q.Z = 0.25f * s;
	}
	q.Normalize();
	return q;
	return FQuat();
}
FMatrix FQuat::MakeRotationMatrixFromXYZ(const FVector & eulerDeg)
{
	FQuat qx = FQuat::FromAxisAngle({1,0,0},eulerDeg.X);
	FQuat qy = FQuat::FromAxisAngle({0,1,0},eulerDeg.Y);
	FQuat qz = FQuat::FromAxisAngle({0,0,1},eulerDeg.Z);

	FQuat q = (qx * qy * qz);
	q.Normalize();

	return q.ToRotationMatrix();  
}
//FQuat FQuat::MakeRotationQuat(const FVector& axis,FVector point,float degree)
//{
//	FQuat p = FQuat(0,point.X,point.Y,point.Z);
//	FQuat q = FromAxisAngle(axis,degree);
//	FQuat conjugateQ = q.Conjugate();
//
//	FQuat rtn =  q * p * conjugateQ;
//	return FQuat(0.0f, rtn.X,rtn.Y,rtn.Z);
//}
//FMatrix FQuat::ToRotationMatrix() const
//{
//	FQuat q = *this;
//	q.Normalize();
//	 
//	float xx = q.X*q.X,yy = q.Y*q.Y,zz = q.Z*q.Z;
//	float xy = q.X*q.Y,xz = q.X*q.Z,yz = q.Y*q.Z;
//	float wx = q.W*q.X,wy = q.W*q.Y,wz = q.W*q.Z;
//
//	// 표준 회전행렬. 너의 FMatrix는 "열 벡터를 인자로 받는 생성자"지만
//	// 내부 저장은 M[row][col]이므로, 아래처럼 각 원소를 정확히 배치.
//	FMatrix R;
//	R.M[0][0] = 1.0f - 2.0f*(yy + zz);
//	R.M[0][1] =        2.0f*(xy - wz);
//	R.M[0][2] =        2.0f*(xz + wy);
//	R.M[0][3] = 0.0f;
//
//	R.M[1][0] =        2.0f*(xy + wz);
//	R.M[1][1] = 1.0f - 2.0f*(xx + zz);
//	R.M[1][2] =        2.0f*(yz - wx);
//	R.M[1][3] = 0.0f;
//
//	R.M[2][0] =        2.0f*(xz - wy);
//	R.M[2][1] =        2.0f*(yz + wx);
//	R.M[2][2] = 1.0f - 2.0f*(xx + yy);
//	R.M[2][3] = 0.0f;
//
//	R.M[3][0] = 0.0f;  R.M[3][1] = 0.0f;  R.M[3][2] = 0.0f;  R.M[3][3] = 1.0f;
//	return R;
//}
 
FQuat FQuat::operator*(const FQuat & b) const
{
	const FQuat& a = *this;
	return FQuat(
		a.W*b.W - a.X*b.X - a.Y*b.Y - a.Z*b.Z, // w
		a.W*b.X + a.X*b.W + a.Y*b.Z - a.Z*b.Y, // x
		a.W*b.Y - a.X*b.Z + a.Y*b.W + a.Z*b.X, // y
		a.W*b.Z + a.X*b.Y - a.Y*b.X + a.Z*b.W  // z
	);
};

FQuat QuatFromEuler(const FVector& deg)
{
	// 단위축
	const FVector AX(1,0,0),AY(0,1,0),AZ(0,0,1);

	FQuat qx = FQuat::FromAxisAngle(AX,deg.X);
	FQuat qy = FQuat::FromAxisAngle(AY,deg.Y);
	FQuat qz = FQuat::FromAxisAngle(AZ,deg.Z);
	 
	return (qx * qy * qz);
}
FVector FQuat::EulerXYZ_FromMatrix(const FMatrix& R_deg)
{
	// R = Rx * Ry * Rz (XYZ 순서의 Tait-Bryan)
	// 행렬 원소(회전 3x3)
	const float r00 = R_deg.M[0][0],r01 = R_deg.M[0][1],r02 = R_deg.M[0][2];
	const float r10 = R_deg.M[1][0],r11 = R_deg.M[1][1],r12 = R_deg.M[1][2];
	const float r20 = R_deg.M[2][0],r21 = R_deg.M[2][1],r22 = R_deg.M[2][2];

	// pitch(Y) = asin(r02)
	float s = r02;
	if(s < -1.0f) s = -1.0f;
	if(s >  1.0f) s =  1.0f;
	float pitchY = std::asin(s);

	float yawZ,rollX;

	// 짐벌락 임계치(|cosY| ~ 0) : |r02| -> 1
	const float eps = 1.0f - 1e-6f;
	if(std::fabs(r02) < eps)
	{
		// 일반 케이스
		// yaw(Z)  = atan2(-r01, r00)
		// roll(X) = atan2(-r12, r22)
		yawZ  = std::atan2(-r01,r00);
		rollX = std::atan2(-r12,r22);
	} else
	{
		// 짐벌락 근처: roll을 0으로 두고 yaw만 일의적으로 추출
		// (다른 선택지도 가능하나 일관성 위해 이 조합 추천)
		yawZ  = std::atan2(r10,r11);
		rollX = 0.0f;
	}

	auto Deg = [](float rad){ return rad * 180.0f / PI; };
	// 반환: (X=roll, Y=pitch, Z=yaw)
	return FVector(Deg(rollX),Deg(pitchY),Deg(yawZ));
} 
FQuat FQuat::EulerToQuat(const FVector& eulerDeg)
{
	const FVector AX(1,0,0),AY(0,1,0),AZ(0,0,1);

	FQuat qx = FQuat::FromAxisAngle(AX,eulerDeg.X);
	FQuat qy = FQuat::FromAxisAngle(AY,eulerDeg.Y);
	FQuat qz = FQuat::FromAxisAngle(AZ,eulerDeg.Z);

	// 회전 순서: Z * Y * X
	FQuat q = qx * qy * qz;
	q.Normalize();
	return q;
}
FVector FQuat::QuatToEulerZYX(const FQuat& q)
{
	FMatrix R = q.ToRotationMatrix();

	float r00 = R.M[0][0],r01 = R.M[0][1],r02 = R.M[0][2];
	float r10 = R.M[1][0],r11 = R.M[1][1],r12 = R.M[1][2];
	float r20 = R.M[2][0],r21 = R.M[2][1],r22 = R.M[2][2];

	// Pitch(Y)
	float pitch = -r20 < -1.0f ? -1.0f : (-r20 > 1.0f ? 1.0f : -r20);
	pitch = std::asin(pitch);

	float yaw,roll;
	if(std::fabs(r20) < 0.9999f) {
		yaw  = std::atan2(r10,r00); // Z
		roll = std::atan2(r21,r22); // X
	} else {
		// 짐벌락에 가까운 경우
		yaw  = std::atan2(-r01,r11);
		roll = 0.0f;
	}

	auto deg = [](float rad){ return rad * 180.0f / PI; };
	return FVector(deg(roll),deg(pitch),deg(yaw)); // (X=roll, Y=pitch, Z=yaw)

}
 

#pragma endregion