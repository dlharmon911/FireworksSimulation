export module fireworks:particle;

import :common;
import :vector;
import :constants;
import :color;

namespace fireworks
{
	export struct particle_t
	{
		vec3f_t m_position;
		vec3f_t m_velocity;
		vec3f_t m_acceleration;
		COLOR_ID m_color_id{ COLOR_ID::BLUE };
		float m_lifetime{ 0.0f };
		float m_age{ 0.0f };
		bool can_shimmer;    // Rolled once at spawn (e.g., 40% chance)
		float shimmer_phase; // Random offset [0, 2*PI] so particles twinkle out of sync
		bool m_active{ true };
	};

	namespace particle
	{
		export struct array_t
		{
			std::array<particle_t, MAX_PARTICLES> m_particles;
			size_t m_count{ 0 };
		};

		export auto clear(array_t& particles) -> void
		{
			particles.m_count = 0;
		}

		static auto random_float(float min, float max) -> float
		{
			std::random_device rd;
			std::mt19937 gen(rd());
			std::uniform_real_distribution<float> dis(min, max);
			return dis(gen);
		}

		static auto init_velocity(particle_t& p, float min_speed, float max_speed) -> void
		{
			float theta = random_float(0.0f, 2.0f * static_cast<float>(ALLEGRO::PI));
			float cos_phi = random_float(-1.0f, 1.0f);
			float sin_phi = std::sqrt(1.0f - cos_phi * cos_phi);
			float magnitude = random_float(min_speed, max_speed);

			p.m_velocity.m_x = magnitude * sin_phi * std::cos(theta);
			p.m_velocity.m_y = magnitude * sin_phi * std::sin(theta);
			p.m_velocity.m_z = magnitude * cos_phi;
		}

		export auto add_particle(array_t& particles, vec3f_t position, COLOR_ID color_id) -> bool
		{
			if (particles.m_count < MAX_PARTICLES)
			{
				particle_t new_particle;
				new_particle.m_position = position;
				new_particle.m_acceleration = { 0.0f, GRAVITY_ACCELERATION, 0.0f };
				new_particle.m_lifetime = 5.0f;
				new_particle.m_color_id = color_id;
				new_particle.can_shimmer = random_float(0.0f, 1.0f) < 0.40f; // 40% chance to shimmer
				new_particle.shimmer_phase = random_float(0.0f, 2.0f * static_cast<float>(ALLEGRO::PI));
				new_particle.m_active = true;

				init_velocity(new_particle, 65.0f, 180.0f);

				particles.m_particles[particles.m_count] = new_particle;
				++particles.m_count;
				return true;
			}

			return false;
		}

		export auto consolidate_particles(array_t& particles) -> void
		{
			size_t alive_count = 0;
			
			for (size_t i = 0; i < particles.m_count; ++i)
			{
				if (particles.m_particles[i].m_active)
				{
					if (alive_count != i)
					{
						particles.m_particles[alive_count] = particles.m_particles[i];
					}
			
					++alive_count;
				}
			}
		
			particles.m_count = alive_count;
		}

		export auto update(particle_t& particle, float delta_time) -> void
		{
			if (!particle.m_active)
			{
				return;
			}

			float half_delta_squared = 0.5f * delta_time * delta_time;
			particle.m_position = vec3::translate(particle.m_position,
				particle.m_velocity.m_x * delta_time + particle.m_acceleration.m_x * half_delta_squared,
				particle.m_velocity.m_y * delta_time + particle.m_acceleration.m_y * half_delta_squared,
				particle.m_velocity.m_z * delta_time + particle.m_acceleration.m_z * half_delta_squared);
			particle.m_velocity = vec3::translate(particle.m_velocity, particle.m_acceleration.m_x * delta_time, particle.m_acceleration.m_y * delta_time, particle.m_acceleration.m_z * delta_time);
			particle.m_age += delta_time;

			if (particle.m_age >= particle.m_lifetime || particle.m_position.m_y > 600.0f)
			{
				particle.m_active = false;
			}
		}

		export auto render(const particle_t& particle, float radius, const ALLEGRO::COLOR& color) -> void
		{
			if (!particle.m_active)
			{
				return;
			}

			vec2f_t projected_position{ particle.m_position.m_x, particle.m_position.m_y };
			vec2::render(projected_position, radius, color);
		}

		export auto render_particles(const array_t& particles, float radius) -> void
		{
			for (size_t i = 0; i < particles.m_count; ++i)
			{
				const particle_t& p = particles.m_particles[i];
				float t = p.m_age / p.m_lifetime;
				ALLEGRO::COLOR color = color::get_color(p.m_color_id, t, p.can_shimmer, p.shimmer_phase);
				render(p, radius, color);
			}
		}

		export auto explode_particles(array_t& particles, vec3f_t position, size_t count, COLOR_ID color_id) -> void
		{
			const size_t current_count = particles.m_count;

			if (current_count + count > MAX_PARTICLES)
			{
				count = MAX_PARTICLES - current_count;
			}

			for (size_t i = 0; i < count; ++i)
			{
				add_particle(particles, position, color_id);
			}
		}
	}
}
