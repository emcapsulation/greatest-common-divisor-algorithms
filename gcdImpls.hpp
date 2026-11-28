#ifndef GCD_IMPLS_HPP
#define GCD_IMPLS_HPP

#include <cstdint>

std::uint64_t gcdStd(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdNaive(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdNaiveReverse(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdEuclid(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdEuclidMod(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdStein(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdSteinMod(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdBoost(std::uint64_t a, std::uint64_t b);
std::uint64_t gcdSedjelmaci(std::uint64_t a, std::uint64_t b);

#endif