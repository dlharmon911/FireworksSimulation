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
	export constexpr float MIN_CAMERA_DISTANCE{ 5.0f }; // From the camera to the world origin
	export constexpr float MAX_CAMERA_DISTANCE{ 20.0f }; // From the camera to the world origin
	export constexpr float CAMERA_INCREMENT{ 0.5f };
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

	export constexpr std::uint8_t BUTTON_PRESSED{ 1 << 0 };
	export constexpr std::uint8_t BUTTON_CHANGED{ 1 << 1 };

	export constexpr std::int32_t SAMPLE_RATE{ 44100 };
	export constexpr std::int32_t BUFFER_COUNT{ 4 };
	export constexpr std::int32_t SAMPLES_PER_BUFFER{ 1024 };
	export constexpr std::int32_t MAX_VOICES{ 4 };
}
