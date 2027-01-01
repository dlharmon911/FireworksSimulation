export module fireworks:color;

import :common;
import :constants;

namespace fireworks
{
	export using palette_t = std::array<ALLEGRO::COLOR, 5>;

    // 2. Define the 5-stop color palette (Bright White -> Ice Blue -> Blue -> Deep Blue -> Dark Blue)
    static constexpr palette_t blue_palette
    { {
        { 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
        { 0.55f, 0.85f, 1.00f, 1.00f }, // 0.25: Electric / Ice Blue
        { 0.10f, 0.45f, 1.00f, 0.90f }, // 0.50: Vibrant Blue
        { 0.05f, 0.15f, 0.65f, 0.60f }, // 0.75: Deep Royal Blue
        { 0.02f, 0.02f, 0.25f, 0.00f }  // 1.00: Dark Blue (fading out)
    } };

	static constexpr palette_t red_palette
	{ {
		{ 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
		{ 1.00f, 0.55f, 0.55f, 1.00f }, // 0.25: Light Red / Pink
		{ 1.00f, 0.10f, 0.10f, 0.90f }, // 0.50: Vibrant Red
		{ 0.65f, 0.05f, 0.05f, 0.60f }, // 0.75: Deep Crimson
		{ 0.25f, 0.02f, 0.02f, 0.00f }  // 1.00: Dark Red (fading out)
	} };

	static constexpr palette_t green_palette
	{ {
		{ 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
		{ 0.55f, 1.00f, 0.55f, 1.00f }, // 0.25: Light Green / Mint
		{ 0.10f, 1.00f, 0.10f, 0.90f }, // 0.50: Vibrant Green
		{ 0.05f, 0.65f, 0.05f, 0.60f }, // 0.75: Deep Forest Green
		{ 0.02f, 0.25f, 0.02f, 0.00f }  // 1.00: Dark Green (fading out)
	} };

	static constexpr palette_t yellow_palette
	{ {
		{ 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
		{ 1.00f, 1.00f, 0.55f, 1.00f }, // 0.25: Light Yellow
		{ 1.00f, 1.00f, 0.10f, 0.90f }, // 0.50: Vibrant Yellow
		{ 0.65f, 0.65f, 0.05f, 0.60f }, // 0.75: Deep Golden Yellow
		{ 0.25f, 0.25f, 0.02f, 0.00f }  // 1.00: Dark Yellow (fading out)
	} };

	static constexpr palette_t orange_palette
	{ {
		{ 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
		{ 1.00f, 0.75f, 0.55f, 1.00f }, // 0.25: Light Orange
		{ 1.00f, 0.45f, 0.10f, 0.90f }, // 0.50: Vibrant Orange
		{ 0.65f, 0.25f, 0.05f, 0.60f }, // 0.75: Deep Burnt Orange
		{ 0.25f, 0.10f, 0.02f, 0.00f }  // 1.00: Dark Orange (fading out)
	} };

	static constexpr palette_t purple_palette
	{ {
		{ 1.00f, 1.00f, 1.00f, 1.00f }, // 0.00: Bright White (flash/ignition)
		{ 0.75f, 0.55f, 1.00f, 1.00f }, // 0.25: Light Lavender
		{ 0.45f, 0.10f, 1.00f, 0.90f }, // 0.50: Vibrant Purple
		{ 0.25f, 0.05f, 0.65f, 0.60f }, // 0.75: Deep Royal Purple
		{ 0.10f, 0.02f, 0.25f, 0.00f }  // 1.00: Dark Purple (fading out)
	} };

	static constexpr std::array<const palette_t*, COLOR_COUNT> palettes
	{ {
		&blue_palette,
		&red_palette,
		&green_palette,
		&yellow_palette,
		&orange_palette,
		&purple_palette
	} };

    namespace color
    {
        // Helper function to linearly interpolate between two ALLEGRO_COLORs
        export auto lerp(const ALLEGRO::COLOR& c1, const ALLEGRO::COLOR& c2, float factor) -> ALLEGRO::COLOR
        {
            return
            {
                c1.r + (c2.r - c1.r) * factor,
                c1.g + (c2.g - c1.g) * factor,
                c1.b + (c2.b - c1.b) * factor,
                c1.a + (c2.a - c1.a) * factor
            };
        }

        // Calculates the firework color for t in [0.0f, 1.0f]
        export auto get_color(COLOR_ID palette_index, float t, bool can_shimmer, float shimmer_phase) -> ALLEGRO::COLOR
        {
			if (std::to_underlying(palette_index) >= COLOR_COUNT)
			{
				throw std::out_of_range("Color palette index out of range.");
			}

			const palette_t& palette = *palettes[std::to_underlying(palette_index)];

			const float shimmer_start = 0.65f;
			if (can_shimmer && t > shimmer_start && t < 1.0f) 
			{
				// Ramp up shimmer intensity smoothly after shimmer_start
				float shimmer_progress = (t - shimmer_start) / (1.0f - shimmer_start);

				// High-frequency sine wave (45.0f controls twinkle speed)
				float wave = std::sinf(t * 45.0f + shimmer_phase);

				// Pull 't' backward toward lighter/brighter palette colors when wave is negative,
				// and push forward toward darker colors when wave is positive
				float fluctuation = wave * 0.22f * shimmer_progress;
				t += fluctuation;
			}

            // 1. Clamp t to ensure it stays safely within [0.0, 1.0]
            if (t <= 0.0f) return al_map_rgba_f(1.0f, 1.0f, 1.0f, 1.0f);
            if (t >= 1.0f) return al_map_rgba_f(0.02f, 0.02f, 0.25f, 0.0f); // Faded dark blue

            // 3. Determine which of the 4 segments t is currently in
            const int num_segments = 4;
            float scaled_t = t * num_segments;       // Maps [0.0, 1.0] to [0.0, 4.0]
            int index = (int)std::floor(scaled_t);       // Finds starting color index (0, 1, 2, or 3)
            float local_t = scaled_t - (float)index; // Progress within the current segment [0.0, 1.0]

            // 4. Interpolate between the two surrounding colors
            return lerp(palette[index], palette[index + 1], local_t);
        }
    }
}
