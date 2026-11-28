#include "gcdImpls.hpp"

#include <boost/integer/common_factor_rt.hpp>

#include <bit>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>


/**
* STD::GCD
* 
* Of C++17 and defined in the <numeric> header.
* Its exact algorithm is implementation defined :D
*/
std::uint64_t gcdStd(std::uint64_t a, std::uint64_t b)
{
    return std::gcd(a, b);
}


/**
* NAIVE APPROACH
* 
* Simply tries each potential divisor, d, from 2 to the minimum of a and b. 
* res saves the greatest common divisor seen so far, starting at 1. If d 
* divides both a and b, then d is a common divisor so set res to that value. 
* By the end of the loop, res stores the greatest common divisor.
*/
std::uint64_t gcdNaive(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    // 1 divides every integer and is therefore the first common factor
    std::uint64_t res{ 1 };
    for (std::uint64_t d{ 2 }; d <= std::min(a, b); ++d)
    {
        // If d is a common factor (divides both a and b), save it in res
        if (a % d == 0 && b % d == 0)
            res = d;
    }
    return res;
}


/**
* REVERSE NAIVE APPROACH
* 
* Tries each potential divisor, d, from the minimum of a and b to 1. Since
* this approach decrements d from largest to smallest, the first common 
* divisor found is automatically greatest, so d can be returned immediately.
*/
std::uint64_t gcdNaiveReverse(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    for (std::uint64_t d{ std::min(a, b) }; d >= 1; --d)
    {
        // If d is a common factor, it's also the greatest since it's being decremented
        if (a % d == 0 && b % d == 0)
            return d;
    }
    return 1;
}


/**
* EUCLIDEAN ALGORITHM (SUBTRACTIONS)
* 
* Repeatedly apply the property that the gcd(a, b) = gcd(a-b, b). Keep
* subtracting the smaller value from the larger until one of the values is
* equal to 0. Then the gcd is the non-zero value, since gcd(a, 0) = |a|.
*/
std::uint64_t gcdEuclid(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    // (a != b) also works in the condition
    while (a != 0) 
    {
        // Keep a as >= b since we subtract b from a in the next step
        if (b > a)
            std::swap(a, b);

        // Replace a with a-b
        a -= b;
    }
    return b;
}


/**
* EUCLIDEAN ALGORITHM (MODULO)
*
* Repeatedly apply the property that the gcd(a, b) = gcd(a mod b, b). Keep
* replacing the larger value with the remainder after dividing by the smaller
* (a mod b) until one value reaches 0. Then the gcd is the non-zero value.
*/
std::uint64_t gcdEuclidMod(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    while (b != 0)
	{
        // Replace a with a mod b
		a %= b;

        // a mod b is always less than b, so swap the values to keep a >= b
		std::swap(a, b);
	}
	return a;
}


/**
* STEIN'S ALGORITHM / BINARY GCD (CLASSIC)
* 
* Repeatedly apply the property gcd(2a, 2b) = 2*gcd(a, b) by dividing both a
* and b by 2 and saving the common power of 2.
* Apply the property gcd(2a, b) = gcd(a, b) where b is odd to make a odd prior
* to starting the main loop.
* 
* In the main loop, apply the property gcd(a, 2b) = gcd(a, b) where a is odd
* by removing factors of 2 from b. Then both a and b are odd.
* Subtract the smaller value from the larger and save in b to make b even
* again before the loop repeats.
* 
* Return a multiplied by the power of 2 saved prior to the main loop.
*/
std::uint64_t gcdStein(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    // Save the highest 2^k which divides both a and b
    int k = std::countr_zero(a | b);

    // Apply gcd(2a, b) = gcd(a, b) to remove factors of 2 from a and make it odd
    a >>= std::countr_zero(a);

    while (b != 0) {
        // Apply gcd(a, 2b) = gcd(a, b) to remove factors of 2 from b and make it odd
        b >>= std::countr_zero(b);        

        // Replace b with the larger minus the smaller, making it even
        // Make a the smaller of the two values
        std::uint64_t minab = std::min(a, b);
        std::uint64_t maxab = std::max(a, b);

        b = maxab - minab;
        a = minab;
    }

    // Return a multiplied by 2^k found at the start, since gcd(2a, 2b) = 2*gcd(a, b)
    return a << k;
}


/**
* STEIN'S ALGORITHM / BINARY GCD (MODULO)
*
* Stein's Algorithm (above), but instead of subtracting the smaller value from
* the larger, take the larger mod the smaller.
*/
std::uint64_t gcdSteinMod(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    int k = std::countr_zero(a | b);
    a >>= std::countr_zero(a);

    while (b != 0) {
        b >>= std::countr_zero(b);

        std::uint64_t minab = std::min(a, b);
        std::uint64_t maxab = std::max(a, b);

        // Replace b with the larger mod the smaller
        // b could be even or odd
        b = maxab % minab;
        a = minab;
    }

    return a << k;
}


/**
* BOOST LIBRARY
*
* Boost Library's implementation!
*/
std::uint64_t gcdBoost(std::uint64_t a, std::uint64_t b)
{
    return boost::integer::gcd(a, b);
}


/**
* THE MIXED BINARY EUCLID ALGORITHM
*
* Applies the property gcd(2a, 2b) = 2*gcd(a, b) to make both a and b odd
* prior to the main loop starting.
* 
* Computes r = a mod b (even or odd), then s = b-r so s has opposite parity
* to r. Then applies the property gcd(2r, s) = gcd(r, s) or 
* gcd(r, 2s) = gcd(r, s) to make both r and s odd. Sets a to the larger and
* b to the smaller before repeating.
* 
* Return a multiplied by the power of 2 saved prior to the main loop.
* 
* Sedjelmaci, S. M. (2009). The Mixed Binary Euclid Algorithm. Electronic 
* Notes in Discrete Mathematics, 35, 169-176.
*/
std::uint64_t gcdSedjelmaci(std::uint64_t a, std::uint64_t b)
{
    if (a == 0 || b == 0 || a == b)
        return std::max(a, b);

    // Save the highest 2^k which divides both a and b
    int k = std::countr_zero(a | b);

    // Make a and b odd by removing factors of 2
    a >>= std::countr_zero(a);
    b >>= std::countr_zero(b);

    while (b > 1) {
        // r = a mod b, could be even or odd
        std::uint64_t r{ a % b };

        // s = b - r, so s has different parity to r
        std::uint64_t s{ b - r };

        // If r is 0 then countr_zero returns the width of the integer
        // The shift would then be UB
        // r = a mod b so if r == 0 then b divides a, so gcd(a, b) = b
        if (r == 0)
            return b << k;

        // Make both r and s odd by removing factors of 2
        r >>= std::countr_zero(r);
        s >>= std::countr_zero(s);

        // a is the larger value and b is the smaller
        a = std::max(r, s);
        b = std::min(r, s);
    }

    // If b ended as 1, gcd(a, 1) = 1 so return 1
    // If b ended as 0, gcd(a, 0) = |a| so return a
    // Multiply by 2^k found before the loop since gcd(2a, 2b) = 2*gcd(a, b)
    return ((b == 1) ? 1 : a) << k;
}
