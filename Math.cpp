// Copyright (c) 2026, Stephen DeVoy

#include "pch.h"
#include "Math.h"

// scratchpad is a vector of bits used to record each multiple.
// if a multiple has been encountered, it's corresponding bit is
// set to 1. This allows us to find the first occurance of a common
// multiple.
std::bitset<MAX_LCM> Math::scratchpad;

// Find the LCM by updating scratchpad with multiples, round robin style,
// for each of the numbers v1 and v2. The first multiple this is found
// that already appears in the scratchpad is the least common multiple.
long Math::lcm(long v1, long v2) {
	long factor = 1;
	long candidate;
	Math::scratchpad.reset();
	while (1) {
		candidate = factor * v1;
		if (candidate >= MAX_LCM) {
			return 0;
		}
		if (Math::scratchpad[candidate]) return candidate;
		Math::scratchpad[candidate] = 1;

		candidate = factor * v2;
		if (candidate >= MAX_LCM) {
			return 0;
		}
		if (Math::scratchpad[candidate]) return candidate;
		Math::scratchpad[candidate] = 1;

		factor += 1;
	}
}

// Compute a new numerator given the old numerator, the old denominator, and a new denominator.
long Math::numeratorGivenLCM(long numerator, long oldDenominator, long newDenominator) {
	return numerator * (newDenominator / oldDenominator);
}

// Find the greatest common divisor of a and b.
long Math::gcd(long a, long b) {
    long larger, smaller;
    if (a == b) {
        if (a == 0) return 0;       /* gcd of 0 and 0 is defined to be 0 */
        return abs(a);              /* gcd of two non zero equal values is either one of the values */
    }
    else if (a == 0) return abs(b); /* gcd of 0 n is n when n is not 0 */
    else if (b == 0) return abs(a); /* gcd of n 0 is n when n is not 0 */
    else if (a > b) {               /* larger is a, smaller is b */
        larger = a;
        smaller = b;
    }
    else {                        /* larger is b, smaller is a */
        larger = b;
        smaller = a;
    }
    int gcd = smaller, remainder;
    /* while remainder is not 0 */
    while ((remainder = larger % smaller) != 0) {
        gcd = remainder;        /* remember remainder */
        larger = smaller;       /* the smaller becomes the larger */
        smaller = remainder;    /* the remainder becomes the smaller */
    }
    return abs(gcd);            /* return the abs of the last non-zero remainder */
}
