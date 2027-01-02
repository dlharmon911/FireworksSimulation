export module fireworks:random;

import :common;

namespace fireworks::random
{
	export auto uniform_float(float min, float max) -> float
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_real_distribution<float> dis(min, max);
		return dis(gen);
	}

	export auto uniform_int(std::int32_t min, std::int32_t max) -> std::int32_t
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<std::int32_t> dis(min, max);
		return dis(gen);
	}
}
