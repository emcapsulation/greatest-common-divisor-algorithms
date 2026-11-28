#ifndef GCD_TIMER
#define GCD_TIMER

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

template <typename Func>
void gcdTimer(
	const std::string& title,	
	Func func,
	const std::vector<std::pair<std::uint64_t, std::uint64_t>>& input)
{
	std::cout << title << '\n';

	auto start = std::chrono::high_resolution_clock::now();

	std::uint64_t sink{};
	for (const auto& [a, b] : input)
	{
		std::uint64_t res = func(a, b);
		sink += res;
	}

	auto end = std::chrono::high_resolution_clock::now();
	auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	std::cout 
		<< "Result: " << std::setw(15) << elapsed.count() << " ms   " 
		<< "Sink: " << sink << '\n';
}

#endif