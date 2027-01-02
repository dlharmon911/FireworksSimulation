export module fireworks:allegro;

import :common;
import :constants;

namespace fireworks::allegro
{
	export auto initialize() -> bool
	{
		if (!al::init())
		{
			std::cerr << "Failed to initialize Allegro." << std::endl;
			return false;
		}

		if (!al::install_keyboard())
		{
			std::cerr << "Failed to install keyboard." << std::endl;
			return false;
		}

		if (!al::install_mouse())
		{
			std::cerr << "Failed to install mouse." << std::endl;
			return false;
		}

		if (!al::audio_addon::install())
		{
			std::cerr << "Failed to install Allegro audio addon." << std::endl;
			return false;
		}
		al::reserve_samples(1);

		if (!al::font_addon::init())
		{
			std::cerr << "Failed to initialize Allegro font addon." << std::endl;
			return false;
		}
		
		if (!al::image_addon::init())
		{
			std::cerr << "Failed to initialize Allegro image addon." << std::endl;
			return false;
		}
		
		if (!al::primitives_addon::init())
		{
			std::cerr << "Failed to initialize Allegro primitives addon." << std::endl;
			return false;
		}

		if (!al::ttf_addon::init())
		{
			std::cerr << "Failed to initialize Allegro TTF addon." << std::endl;
			return false;
		}

		return true;
	}

	export auto shutdown() -> void
	{
		if (al::ttf_addon::is_initialized())
		{
			al::ttf_addon::shutdown();
		}
		
		if (al::primitives_addon::is_initialized())
		{
			al::primitives_addon::shutdown();
		}
		
		if (al::image_addon::is_initialized())
		{
			al::image_addon::shutdown();
		}
		
		if (al::font_addon::is_initialized())
		{
			al::font_addon::shutdown();
		}

		if (al::audio_addon::is_installed())
		{
			al::audio_addon::shutdown();
		}

		if (al::is_mouse_installed())
		{
			al::uninstall_mouse();
		}

		if (al::is_keyboard_installed())
		{
			al::uninstall_keyboard();
		}

		if (al::is_system_installed())
		{
			al::uninstall_system();
		}
	}
}
