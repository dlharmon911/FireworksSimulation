export module fireworks:sound;

import :common;
import :constants;
import :random;

namespace fireworks
{
    export struct sound_t
    {
        bool m_active{ false };
        float m_time{ 0.0f };
        float m_duration{ 1.8f };      // Total length in seconds
        float m_last_sample{ 0.0f };   // Used for the low-pass filter
		float m_pitch_offset{ 1.0f };   // Varies the rumble depth per firework
        float left_gain{ 0.707f };
        float right_gain{ 0.707f };
    };

    namespace sound
    {
		export using voices_t = std::vector<sound_t>;


        export auto trigger_explosion(voices_t& voices, float pan = 0.0f)
        {
            pan = std::clamp(pan, -1.0f, 1.0f);

            // Constant-power panning math: maps [-1, 1] to angle [0, PI/2]
            float angle = (pan + 1.0f) * 0.25f * static_cast<float>(ALLEGRO::PI);
            float l_gain = std::cosf(angle);
            float r_gain = std::sinf(angle);

            for (auto& v : voices) 
            {
                if (!v.m_active) 
                {
                    v.m_active = true;
                    v.m_time = 0.0f;
                    v.m_last_sample = 0.0f;

                    // Randomize duration and pitch slightly so overlapping blasts sound distinct
                    v.m_duration = 1.4f + random::uniform_float(0.0f, 0.8f);
                    v.m_pitch_offset = 0.7f + random::uniform_float(0.0f, 0.6f);
                    v.left_gain = l_gain;
                    v.right_gain = r_gain;
                    return;
                }
            }

			// If all voices are active, overwrite the oldest one
			auto oldest_voice = std::min_element(voices.begin(), voices.end(), [](const sound_t& a, const sound_t& b) {
				return a.m_time > b.m_time;
				});
			if (oldest_voice != voices.end())
			{
				oldest_voice->m_active = true;
				oldest_voice->m_time = 0.0f;
				oldest_voice->m_last_sample = 0.0f;
				oldest_voice->m_duration = 1.4f + random::uniform_float(0.0f, 0.8f);
				oldest_voice->m_pitch_offset = 0.7f + random::uniform_float(0.0f, 0.6f);
				oldest_voice->left_gain = l_gain;
				oldest_voice->right_gain = r_gain;
			}
        }


        export auto fill_buffer(voices_t& voices, float* buffer, int num_samples) -> void
        {
            float dt = 1.0f / SAMPLE_RATE;

            for (int i = 0; i < num_samples; ++i) 
            {
                float mix_left = 0.0f;
                float mix_right = 0.0f;

                // Loop through every voice and sum their audio outputs
                for (auto& v : voices) 
                {
                    if (!v.m_active) continue;

                    float white_noise = random::uniform_float(0.0f, 1.0f) * 2.0f - 1.0f;

                    // Apply pitch variation to the low-pass filter cutoff
                    float cutoff = (0.35f * std::expf(-v.m_time * 2.5f) + 0.02f) * v.m_pitch_offset;
                    float filtered = v.m_last_sample + cutoff * (white_noise - v.m_last_sample);
                    v.m_last_sample = filtered;

                    float envelope = std::expf(-v.m_time * 3.0f);
                    float mono_sample = filtered * envelope * 1.5f;

                    // Distribute mono signal to left and right channels
                    mix_left += mono_sample * v.left_gain;
                    mix_right += mono_sample * v.right_gain;

                    v.m_time += dt;
                    if (v.m_time >= v.m_duration) {
                        v.m_active = false;
                    }
                }

                // Write interleaved samples to buffer
                buffer[i * 2] = std::clamp(mix_left, -1.0f, 1.0f);  // Left channel
                buffer[i * 2 + 1] = std::clamp(mix_right, -1.0f, 1.0f); // Right channel
            }
        }
    }
}