#pragma once
#include "FVector.h"

struct FQuaternion;

/**
* Row(Vector) Major Matrix
* A four-dimensional Matrix
*/

struct FMatrix
{
public:
	FMatrix();
	FMatrix(const FVector4& col0,const FVector4& col1,const FVector4& col2,const FVector4& col3);

public:
	void Transpose();

	void RowToColumn() {
		Transpose();
	}
	void ColumnToRow() {
		Transpose();
	}

	FMatrix  operator+(const FMatrix& rhs) const;
	FMatrix& operator+=(const FMatrix& rhs);
	FMatrix  operator-(const FMatrix& rhs) const;
	FMatrix& operator-=(const FMatrix& rhs);

	FMatrix operator*(const FMatrix& rhs) const;
	FMatrix  operator*(const float rhs) const;

	FMatrix& operator*=(const float rhs);

	static const FMatrix Identity;

public:
	bool Inverse(FMatrix& out) const;

	//static FMatrix MakeModelMatrix(const FVector& pos,const FVector& rot,const FVector& scale);
	static FMatrix MakeModelMatrix(const FVector& pos, const FQuaternion& quat,const FVector& scale);

	 
	static FMatrix MakeScaleMatrix(const float scale);
	static FMatrix MakeScaleMatrix(const FVector& scale);
	static FMatrix MakeScaleMatrix(const float scale0,const float scale1,const float scale2);

	static FMatrix MakeRotationXMatrix(const float degree);
	static FMatrix MakeRotationYMatrix(const float degree);
	static FMatrix MakeRotationZMatrix(const float degree);
	static FMatrix MakeEulerMatrix(const FVector& rotDegree);

	static FMatrix MakeTranslationMatrix(const FVector& tranlation);
	static FMatrix MakeTranslationMatrix(const FVector4& tranlation);
	 
	static FMatrix MakeLookAt(const FVector& eye,const FVector& at,const FVector& up);
	static FMatrix MakeLookAtWithoutTranslation(const FVector& at,const FVector& up);
	static FMatrix MakePerspectiveMatrix(const float fovy,const float aspect,const float zNear,const float zFar);
	static FMatrix MakeOrthographicMatrix(const float left,const float right,const float bottom,const float top,const float zNear,const float zFar);

	static FMatrix L_MakePerspectiveMatrix(const float fovz,const float aspect,const float zNear,const float zFar);
	static FMatrix L_MakeLookAt(const FVector& eye,const FVector& at,const FVector& up);

public:
	float M[4][4];

};

/**
* Quaternion
* Row(Vector) Major Matrix 
* W X Y Z 
*/

enum class ERotationOrder {
	ZYX,XYZ,YXZ,ZXY,YZX,XZY
};
enum class ERotationSpace {
	Local,World 
};
//struct FQuat
//{
//	float W,X,Y,Z;
//
//	static const FQuat Identity;
//
//	FQuat(): W(1),X(0),Y(0),Z(0) {}
//	FQuat(float w,float x,float y,float z): W(w),X(x),Y(y),Z(z) {}
//
//	float LengthSquared() const;
//
//	float Length() const;
//
//	void Normalize();
//
//	FQuat Conjugate() const; 
//	FQuat Inverse() const;
//
//	static FMatrix MakeRotationMatrix(const FVector& axis,float degree);
//	static FQuat FromAxisAngle(const FVector& axis,float degree); 
//	static FMatrix MakeRotationMatrixFromXYZ(const FVector& eulerDeg);
//
//
//
//	FMatrix ToRotationMatrix() const;  
//	FQuat operator* (const FQuat& b) const;
//	 
//	
//
//	inline float Clamp(float v,float lo,float hi)
//	{
//		return (v < lo) ? lo : (v > hi ? hi : v);
//	}
//
//	static FQuat EulerToQuat(const FVector& eulerDeg);
//	static FVector QuatToEulerXYZ(const FQuat& q);
//	    
//};
//
//
////inline FVector QuatToEuler(const FQuat& q)
//	//{
//	//	FMatrix R = q.ToRotationMatrix();
//
//	//	float r00 = R.M[0][0],r01 = R.M[0][1],r02 = R.M[0][2];
//	//	float r10 = R.M[1][0],r11 = R.M[1][1],r12 = R.M[1][2];
//	//	float r20 = R.M[2][0],r21 = R.M[2][1],r22 = R.M[2][2];
//
//	//	// 회전 순서 ZYX (roll=X, pitch=Y, yaw=Z)
//	//	float pitchY = std::asin(std::clamp(-r20,-1.0f,1.0f));
//	//	float yawZ,rollX;
//
//	//	if(std::fabs(r20) < 0.9999f) {
//	//		yawZ  = std::atan2(r10,r00);
//	//		rollX = std::atan2(r21,r22);
//	//	} else {
//	//		// 짐벌락 근처
//	//		yawZ  = std::atan2(-r01,r11);
//	//		rollX = 0.0f;
//	//	}
//
//	//	auto deg = [](float rad){ return rad * 180.0f / PI; };
//	//	return FVector(deg(rollX),deg(pitchY),deg(yawZ));
//	//} 