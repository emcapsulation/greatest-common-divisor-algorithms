#include "gcdImpls.hpp"
#include "gcdTimer.hpp"

#include <iostream>
#include <random>
#include <vector>


constexpr int inputSize{ 10'000'000 };


std::vector<std::pair<std::uint64_t, std::uint64_t>> generateInput(std::size_t n)
{
	static std::mt19937 rng(std::random_device{}());
	std::uniform_int_distribution<std::uint64_t> dist(
		std::numeric_limits<std::uint64_t>::min(),
		std::numeric_limits<std::uint64_t>::max()
	);

	std::vector<std::pair<std::uint64_t, std::uint64_t>> v;
	v.reserve(n);

	for (std::size_t i{}; i < n; ++i)
	{
		v.emplace_back(dist(rng), dist(rng));
	}

	return v;
}

void addTestCases(std::vector<std::pair<std::uint64_t, std::uint64_t>>& oInput)
{
	std::vector<std::pair<std::uint64_t, std::uint64_t>> testCases = {
		{ std::numeric_limits<std::uint64_t>::max(), std::numeric_limits<std::uint64_t>::max() },
		{ 0, 0 },
		{ 0, 1 }, { 1, 0 },
		{ 0, std::numeric_limits<std::uint64_t>::max() }, { std::numeric_limits<std::uint64_t>::max(), 0 },
		{ 10'000, 9'999 }, { 9'999, 10'000 },
		{ 1, 10'000 }, { 10'000, 1 },
		{ 5, 10 },
		{ 99991, 99989 }
	};

	for (std::size_t i{}; i < testCases.size(); ++i)
	{
		oInput[i] = testCases[i];
	}
}

int main() 
{
	auto input = generateInput(inputSize);
	addTestCases(input);

	gcdTimer("STD::GCD", gcdStd, input);
	// gcdTimer("NAIVE APPROACH", gcdNaive, input);
	// gcdTimer("REVERSE NAIVE APPROACH", gcdNaiveReverse, input);	
	gcdTimer("EUCLIDEAN ALGORITHM (SUBTRACTIONS)", gcdEuclid, input);
	gcdTimer("EUCLIDEAN ALGORITHM (MODULO)", gcdEuclidMod, input);
	gcdTimer("STEIN'S ALGORITHM / BINARY GCD (CLASSIC)", gcdStein, input);
	gcdTimer("STEIN'S ALGORITHM / BINARY GCD (MODULO)", gcdSteinMod, input);
	gcdTimer("BOOST LIBRARY", gcdBoost, input);
	gcdTimer("THE MIXED BINARY EUCLID ALGORITHM", gcdSedjelmaci, input);

	return 0;
}


