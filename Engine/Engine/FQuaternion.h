#pragma once
#include "FMatrix.h"


struct FQuaternion
{
public:
	
	float X,Y,Z,W;
	
	static FQuaternion Identity;
public:

	FQuaternion():X(0),Y(0),Z(0),W(0){}
	FQuaternion(float x, float y, float z, float w):X(x),Y(y),Z(z),W(w){}
	FQuaternion(const FVector& normal, const float degree);
	FVector RotateVector(const FVector& v)const;
	//FQuaternion Rotate(const FVector& axis,const float degree);
	FVector ToEulerDegree() ;
	FVector GetForward() const;
	FVector GetUp() const;
	FVector GetRight() const;

	void Normalize();
	static FMatrix MakeRotateMatrix(const FQuaternion& quat);
	static FQuaternion EulerToQuaternion(const FVector& eulerDegree);
	FQuaternion operator* (const FQuaternion& rhs) const;

};