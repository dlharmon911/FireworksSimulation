export module fireworks:constants;

import :common;

namespace fireworks
{
	export constexpr size_t MAX_PARTICLES{ 15000 };
	export constexpr float PARTICLE_RADIUS{ 1.0f };
	export constexpr std::int32_t PARTICLE_COUNT_MIN{ 400 };
	export constexpr std::int32_t PARTICLE_COUNT_MAX{ 1000 };
	// World units: +x right, +y up, +z away from the camera
	export constexpr float GRAVITY_ACCELERATION{ 0.8f };
	export constexpr float PARTICLE_SPEED_MIN{ 0.65f };
	export constexpr float PARTICLE_SPEED_MAX{ 1.8f };
	export constexpr float CAMERA_DISTANCE{ 5.0f }; // From the camera to the world origin
	export constexpr float NEAR_PLANE{ 0.1f };

	export enum class COLOR_ID : size_t
	{
		BLUE,
		RED,
		GREEN,
		YELLOW,
		ORANGE,
		PURPLE,
		RAINBOW
	};

	export constexpr size_t COLOR_COUNT{ 7 };
}
