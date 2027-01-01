export module fireworks:constants;

import :common;

namespace fireworks
{
	export constexpr size_t MAX_PARTICLES{ 15000 };
	export constexpr float PARTICLE_RADIUS{ 1.0f };
	export constexpr std::int32_t PARTICLE_COUNT_MIN{ 400 };
	export constexpr std::int32_t PARTICLE_COUNT_MAX{ 1000 };
	export constexpr float GRAVITY_ACCELERATION{ 80.0f }; // Pixels per second squared

	export enum class COLOR_ID : size_t
	{
		BLUE,
		RED,
		GREEN,
		YELLOW,
		ORANGE,
		PURPLE
	};

	export constexpr size_t COLOR_COUNT{ 6 };
}
