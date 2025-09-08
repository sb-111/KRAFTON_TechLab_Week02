#pragma once
class MathUtil
{
public:
	template <typename T>
	static T Clamp(const T& min,const T& max, const T& inValue)
	{
		T outValue;
		if(inValue < min)
		{
			outValue = min;
		} 
		else if(inValue > max)
		{
			outValue = max;
		}
		else
		{
			outValue = inValue;
		}
		return outValue;
	}
};