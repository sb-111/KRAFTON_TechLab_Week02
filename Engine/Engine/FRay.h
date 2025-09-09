#pragma once
#include "FVector.h"
#include "math.h"

struct FRay
{
	FVector Origin ;
	FVector Dir;


	static FRay ScreenToRay(int mouseX,int mouseY,
					const FMatrix& invView,const FMatrix& invProj,
					float viewportW,float viewportH,FVector& outNear,FVector& outFar)
	{
		auto ndc = [&](float x,float y,float z)
		{
			float nx = 2.0f * (x / viewportW) - 1.0f;
			float ny = 1.0f - 2.0f * (y / viewportH);

			return FVector4(nx,ny,z,1.0f);
		};

		FVector4 pNear = ndc((float)mouseX,(float)mouseY,0.0f);
		FVector4 pFar = ndc((float)mouseX,(float)mouseY,1.0f);

		auto Unproject = [&](FVector4 p)
		{
			FVector4 v = p * invProj;
			FVector4 w = v * invView;
			w /= w.W;
			return FVector(w.X,w.Y,w.Z);
		};

		FVector nearWS = Unproject(pNear);
		FVector farWS = Unproject(pFar);

		outNear = nearWS;
		outFar = farWS;

		FRay r;
		r.Origin = nearWS;
		r.Dir = (farWS - nearWS);
		r.Dir.Normalize();

		return r;
	}

	static bool RayPlaneHit(const FRay& r,const FVector& p0,FVector& N,FVector& outHit,float& outT)
	{
		// normal dot ( p - p )  
		N.Normalize(); //PLANE NORMAL

		float denom = N.Dot(r.Dir); //PLANENORMAL DOT RAYDIR

		if(abs(denom) < 1e-10) return false;

		float dew =(p0 - r.Origin).Dot(N);

		float t = dew / denom;
		if(t < 0.0f) return false;

		outHit = r.Origin + r.Dir * t;
		outT = t;

		return true;
	}

	//static bool RayPlaneHit(const FRay& r,FVector& localAxis,FVector& outHit)
	//{
	//	// normal dot ( p - p )  
	//	N.Normalize();

	//	float denom = N.Dot(r.Dir);

	//	if(abs(denom) < 1e-10) return false;

	//	float dew =(p0 - r.Origin).Dot(N);

	//	float t = dew / denom;
	//	if(t < 0.0f) return false;

	//	outHit = r.Origin + r.Dir * t;
	//	outT = t;

	//	return true;
	//}
};