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

	static FMatrix MakeScaleMatrix(const float scale);
	static FMatrix MakeScaleMatrix(const FVector& scale);
	static FMatrix MakeScaleMatrix(const float scale0,const float scale1,const float scale2);

	static FMatrix MakeRotationEulerMatrix(const FVector& rotDegree);
	static FMatrix MakeRotationXMatrix(const float degree);
	static FMatrix MakeRotationYMatrix(const float degree);
	static FMatrix MakeRotationZMatrix(const float degree);

	static FMatrix MakeTranslationMatrix(const FVector& tranlation);
	static FMatrix MakeTranslationMatrix(const FVector4& tranlation);

	static FMatrix MakeModelMatrix(const FVector& pos,const FVector& rot,const FVector& scale);
	static FMatrix MakeLookAt(const FVector& eye,const FVector& at,const FVector& up);
	static FMatrix MakeLookAtWithoutTranslation(const FVector& at,const FVector& up);
	static FMatrix MakePerspectiveMatrix(const float fovy,const float aspect,const float zNear,const float zFar);
	static FMatrix MakeOrthographicMatrix(const float left,const float right,const float bottom,const float top,const float zNear,const float zFar);

	static FMatrix L_MakePerspectiveMatrix(const float fovz,const float aspect,const float zNear,const float zFar);
	static FMatrix L_MakeLookAt(const FVector& eye,const FVector& at,const FVector& up);

public:
	float M[4][4];

};
