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

		export auto project_to_2d(const vec3f_t& vec) -> vec2f_t
		{
			if (vec.m_z == 0.0f)
			{
				return { vec.m_x, vec.m_y };
			}
			else
			{
				float scale = 1.0f / vec.m_z;
				return { vec.m_x * scale, vec.m_y * scale };
			}
		}
	}

}
