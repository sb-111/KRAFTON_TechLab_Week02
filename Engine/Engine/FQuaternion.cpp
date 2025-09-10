#include "FQuaternion.h"


FQuaternion FQuaternion::Identity = FQuaternion(0,0,0,1);


/// <summary>
///	벡터v를 회전 축 normal로 degree만큼 회전시켜주는 쿼터니온
/// </summary>
/// <param name="normal"></param>
/// <param name="degree"></param>
FQuaternion::FQuaternion(const FVector& normal, const float degree)
{
	float theta = degree * ToRadian * 0.5f;
	float cos = cosf(theta);
	float sin = sinf(theta);

	W = cos;
	FVector xyz = normal * sin;
	X = xyz.X;
	Y = xyz.Y;
	Z = xyz.Z;
}

//X = pith
//Y = yaw
//Z = roll
FQuaternion FQuaternion::EulerToQuaternion(const FVector& eulerDegree)
{
	FVector eulerHalfRad = eulerDegree * ToRadian * 0.5f;
	float cp = cosf(eulerHalfRad.X);
	float cy = cosf(eulerHalfRad.Y);
	float cr = cosf(eulerHalfRad.Z);
	float sp = sinf(eulerHalfRad.X);
	float sy = sinf(eulerHalfRad.Y);
	float sr = sinf(eulerHalfRad.Z);

	FQuaternion quat;
	quat.W = sy * sp * sr + cy * cp * cr;
	quat.X = sy * sr * cp + sp * cy * cr;
	quat.Y = sy * cp * cr - sp * sr * cy;
	quat.Z = -sy * sp * cr + sr * cy * cp;
	return quat;
}


/// <summary>
/// 현재 쿼터니온에 축과 회전각도에 대한 정보가 저장되어 있음
/// </summary>
/// <param name="v"></param>
/// <returns></returns>
FVector FQuaternion::RotateVector(const FVector& v)const
{
	//이득우 게임수학 571p
	//각도 = 세타 * 0.5f
	FVector q(X,Y,Z); //(cos, sin * n) 에서 (sin * n)에 해당하는 값
	FVector t = q.Cross(v) * 2.0f;
	FVector result = v + (t * W) + q.Cross(t);  //W = cos
	return result;
}
//FQuaternion FQuaternion::Rotate(const FVector& axis,const float degree)
//{
//	float w = cosf(degree * ToRadian * 0.5f);
//	FVector r = sinf(degree * ToRadian * 0.5f) * axis;
//	FVector v = FVector(X,Y,Z);
//	FVector t = 2 * r.Cross(v);
//	
//	FVector resultVt3 = v + w * t + r.Cross(t);
//	return FQuaternion(resultVt3, 0.0f);
//}
FVector FQuaternion::ToEulerDegree() 
{
	Normalize();
	FVector result;
	float sinrCosp = 2 * (W * Z + X * Y);
	float cosrCosp = 1 - 2 * (Z * Z + X * X);
	result.Z = atan2f(sinrCosp,cosrCosp) * ToDegree;

	float pitchTest = W * X - Y * Z;
	float asinThreshold = 0.4999995f;
	float sinp = 2 * pitchTest;

	if(pitchTest < -asinThreshold)
	{
		result.X = -90.0f;
	}
	else if(pitchTest > asinThreshold)
	{
		result.X = 90.0f;
	}
	else
	{
		result.X = asinf(sinp) * ToDegree;
	}

	float sinyCosp = 2 * (W * Y + X * Z);
	float cosyCosp = 1.0f - 2 * (X * X + Y * Y);
	result.Y = atan2f(sinyCosp,cosyCosp) * ToDegree;
	return result;
}
FMatrix FQuaternion::MakeRotateMatrix(const FQuaternion& quat)
{
	float X = quat.X;
	float Y = quat.Y;
	float Z = quat.Z;
	float W = quat.W;
	FVector4 localAxisX = FVector4(1 - 2 * (Y * Y + Z * Z), 2 * (X * Y + Z * W), 2 * (X * Z - Y * W), 0);
	FVector4 localAxisY = FVector4(2 * (X * Y - Z * W), 1 - 2 * (X * X + Z * Z), 2 * (Y * Z + X * W), 0);
	FVector4 localAxisZ = FVector4(2 * (X * Z + Y * W), 2 * (Y * Z - X * W), 1 - 2 * (X * X + Y * Y), 0);
	FMatrix result = FMatrix(localAxisX,localAxisY,localAxisZ,FVector4(0,0,0,1));
	result.Transpose();
	return result;
}

FVector FQuaternion::GetRight() const
{
	return	FVector(1 - 2 * (Y * Y + Z * Z),2 * (X * Y + Z * W),2 * (X * Z - Y * W));
}
FVector FQuaternion::GetUp() const
{
	return	FVector(2 * (X * Y - Z * W),1 - 2 * (X * X + Z * Z),2 * (Y * Z + X * W));
}
FVector FQuaternion::GetForward() const
{
	return	FVector(2 * (X * Z + Y * W),2 * (Y * Z - X * W),1 - 2 * (X * X + Y * Y));
}
void FQuaternion::Normalize()
{
	float len = sqrtf(X*X + Y*Y + Z*Z + W*W);
	if(len > 1e-6f) // 0으로 나누는 걸 방지
	{
		float rcpLen = 1 / len;
		X *= rcpLen;
		Y *= rcpLen;
		Z *= rcpLen;
		W *= rcpLen;
	} else
	{
		// 길이가 거의 0이면 단위 쿼터니언으로 초기화
		X = Y = Z = 0.0f;
		W = 1.0f;
	}
}

FQuaternion FQuaternion::operator*	(const FQuaternion& quat) const
{
	FQuaternion result;
	FVector v1(X,Y,Z);
	FVector v2(quat.X,quat.Y,quat.Z);
	result.W = W*quat.W - v1.Dot(v2);
	FVector v = v1 * quat.W + v2 * W + v1.Cross(v2);
	result.X = v.X;
	result.Y = v.Y;
	result.Z = v.Z;
	result.Normalize();
	return result;
}
