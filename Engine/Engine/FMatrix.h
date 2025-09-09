#pragma once


struct FVector;
struct FVector4;

const float PI = 3.14159265359f;

/**
* Row(Vector) Major Matrix
* A four-dimensional Matrix 
*/

struct FMatrix
{ 
public:
	FMatrix();
	FMatrix(FVector4 col0, FVector4 col1, FVector4 col2, FVector4 col3);

public:
	void Transpose();
	 
	void RowToColumn() { Transpose(); }
	void ColumnToRow() { Transpose(); }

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

	static FMatrix MakeScaleMatrix(float scale);
	static FMatrix MakeScaleMatrix(float scale0, float scale1, float scale2); 

	static FMatrix MakeRotationXMatrix(float degree);
	static FMatrix MakeRotationYMatrix(float degree);
	static FMatrix MakeRotationZMatrix(float degree);
	  
	static FMatrix MakeTranslationMatrix(FVector tranlation);
	static FMatrix MakeTranslationMatrix(FVector4 tranlation);

	static FMatrix MakeLookAt(FVector eye, FVector at, FVector up);
	static FMatrix MakeLookAtWithoutTranslation(FVector at, FVector up);
 	static FMatrix MakePerspectiveMatrix(float fovy, float aspect, float zNear, float zFar); 
	static FMatrix MakeOrthographicMatrix(float left, float right, float bottom, float top, float zNear, float zFar);

	static FMatrix L_MakePerspectiveMatrix(float fovz, float aspect, float zNear, float zFar);
	static FMatrix L_MakeLookAt(FVector eye, FVector at, FVector up);

public:
	float M[4][4];
	 
};

/**
* Quaternion
* Row(Vector) Major Matrix 
*/

enum class ERotationOrder {
	ZYX,XYZ,YXZ,ZXY,YZX,XZY
};
enum class ERotationSpace {
	Local,World 
};
struct FQuat
{
	float W,X,Y,Z;

	static const FQuat Identity;

	FQuat(): W(1),X(0),Y(0),Z(0) {}
	FQuat(float w,float x,float y,float z): W(w),X(x),Y(y),Z(z) {}

	float LengthSquared() const;

	float Length() const;

	void Normalize();

	FQuat Conjugate() const;

	FQuat Inverse() const;

	static FQuat FromAxisAngle(const FVector& axis,float degree);
	static FQuat FromRotationMatrix(const FMatrix& R);

	FMatrix ToRotationMatrix() const; 
	FQuat operator* (const FQuat& b) const;

	FQuat QuatFromEuler(const FVector& deg,ERotationOrder order = ERotationOrder::XYZ);
	
	inline float Clamp(float v,float lo,float hi)
	{
		return (v < lo) ? lo : (v > hi ? hi : v);
	}

	FQuat EulerToQuat(const FVector& eulerDeg);
	FVector QuatToEulerZYX(const FQuat& q);
	static FVector EulerXYZ_FromMatrix(const FMatrix& R_deg);
	static FVector EulerZYX_FromMatrix(const FMatrix& R_deg);
	 
	FMatrix MakeSRT(const FVector& T,const FQuat& R,const FVector& S);
};


//inline FVector QuatToEuler(const FQuat& q)
	//{
	//	FMatrix R = q.ToRotationMatrix();

	//	float r00 = R.M[0][0],r01 = R.M[0][1],r02 = R.M[0][2];
	//	float r10 = R.M[1][0],r11 = R.M[1][1],r12 = R.M[1][2];
	//	float r20 = R.M[2][0],r21 = R.M[2][1],r22 = R.M[2][2];

	//	// 회전 순서 ZYX (roll=X, pitch=Y, yaw=Z)
	//	float pitchY = std::asin(std::clamp(-r20,-1.0f,1.0f));
	//	float yawZ,rollX;

	//	if(std::fabs(r20) < 0.9999f) {
	//		yawZ  = std::atan2(r10,r00);
	//		rollX = std::atan2(r21,r22);
	//	} else {
	//		// 짐벌락 근처
	//		yawZ  = std::atan2(-r01,r11);
	//		rollX = 0.0f;
	//	}

	//	auto deg = [](float rad){ return rad * 180.0f / PI; };
	//	return FVector(deg(rollX),deg(pitchY),deg(yawZ));
	//} 