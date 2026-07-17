#ifndef RICH_RANDOM
#define RICH_RANDOM

#include <random>

namespace Rich {
namespace Random {
std::mt19937_64 gen(std::random_device{}());
template<class T> std::enable_if_t<std::is_integral<T>::value, T> Generate(T min, T max) noexcept {
	std::uniform_int_distribution<T> dist(min, max);
	return dist(gen);
}
template<class T> std::enable_if_t<std::is_floating_point<T>::value, T> Generate(T min, T max) noexcept {
	std::uniform_real_distribution<T> dist(min, max);
	return dist(gen);
}
template<class T = int>
T Rand(T min = std::numeric_limits<T>::min(), T max = std::numeric_limits<T>::max()) noexcept {
	if (min > max) return Generate<T>(max, min);
	return Generate<T>(min, max);
}
template<class T = int> T RandMin(T min) noexcept { return Rand<T>(min, std::numeric_limits<T>::max()); }
template<class T = int> T RandMax(T max) noexcept { return Rand<T>(std::numeric_limits<T>::min(), max); }
} using Random::Rand; using Random::RandMax; using Random::RandMin;
}

#endif // RICH_RANDOM
