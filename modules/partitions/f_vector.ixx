export module fireworks:vector;

import :common;

namespace fireworks
{
	export struct vec2f_t
	{
		float m_x{0.0f};
		float m_y{0.0f};
	};

	export struct vec3f_t
	{
		float m_x{ 0.0f };
		float m_y{ 0.0f };
		float m_z{ 0.0f };
	};

	namespace vec2
	{
		export auto translate(const vec2f_t& vec, float x, float y) -> vec2f_t
		{
			return { vec.m_x + x, vec.m_y + y };
		}

		export auto scale(const vec2f_t& vec, float factor) -> vec2f_t
		{
			return { vec.m_x * factor, vec.m_y * factor };
		}

		export auto render(const vec2f_t& vec, float radius, const ALLEGRO::COLOR& color) -> void
		{
			al::draw_filled_circle(vec.m_x, vec.m_y, radius, color);
		}

		export auto screen(const vec2f_t& vec) -> vec2f_t
		{
			ALLEGRO::BITMAP target{ al::get_target_bitmap() };
			float width{ static_cast<float>(al::get_bitmap_width(target)) };
			float height{ static_cast<float>(al::get_bitmap_height(target)) };

			// Both axes scale by the height so bursts stay round at any aspect ratio
			return { 0.5f * (width + vec.m_x * height), 0.5f * (1.0f - vec.m_y) * height };
		}
	}

	namespace vec3
	{
		export auto translate(const vec3f_t& vec, float x, float y, float z) -> vec3f_t
		{
			return { vec.m_x + x, vec.m_y + y, vec.m_z + z };
		}
		
		export auto scale(const vec3f_t& vec, float factor) -> vec3f_t
		{
			return { vec.m_x * factor, vec.m_y * factor, vec.m_z * factor };
		}

		export auto translate_z(const vec3f_t& vec, float dz) -> vec3f_t
		{
			return { vec.m_x, vec.m_y, vec.m_z + dz };
		}

		export auto project(const vec3f_t& vec) -> vec2f_t
		{
			return { vec.m_x / vec.m_z, vec.m_y / vec.m_z };
		}

		export auto rotate_xz(const vec3f_t& vec, float angle) -> vec3f_t
		{
			float cos_angle = std::cos(angle);
			float sin_angle = std::sin(angle);
			return 
			{
				vec.m_x * cos_angle - vec.m_z * sin_angle, 
				vec.m_y, 
				vec.m_x * sin_angle + vec.m_z * cos_angle 
			};
		}
	}
}
