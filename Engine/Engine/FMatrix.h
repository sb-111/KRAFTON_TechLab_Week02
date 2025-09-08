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
	static FMatrix MakeLookAtWithoutTranslation(FVector eye, FVector at, FVector up);
 	static FMatrix MakePerspectiveMatrix(float fovy, float aspect, float zNear, float zFar); 
	static FMatrix MakeOrthographicMatrix(float left, float right, float bottom, float top, float zNear, float zFar);

	static FMatrix L_MakePerspectiveMatrix(float fovz, float aspect, float zNear, float zFar);
	static FMatrix L_MakeLookAt(FVector eye, FVector at, FVector up);

public:
	float M[4][4];
	 
};
 