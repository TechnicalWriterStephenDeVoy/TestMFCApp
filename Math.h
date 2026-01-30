#pragma once
#include <bitset>

#define MAX_LCM 10000000

class Math
{
public:
	static std::bitset<MAX_LCM> scratchpad;

public:
	static long lcm(long, long);
	static long numeratorGivenLCM(long, long, long);
	static long gcd(long, long);
};

