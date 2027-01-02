import fireworks;

namespace fireworks
{
	struct app_t
	{
		ALLEGRO::DISPLAY m_display{ nullptr };
		ALLEGRO::EVENT_QUEUE m_event_queue{ nullptr };
		ALLEGRO::TIMER m_timer{ nullptr };
		ALLEGRO::FONT m_font{ nullptr };
		ALLEGRO::AUDIO_STREAM m_audio_stream{ nullptr };
		std::unique_ptr<particle::array_t> m_particles;
		bool m_running{ true };
		bool m_update{ true };
		bool m_fullscreen{ false };
		sound::voices_t m_voices;
		std::array<std::uint8_t, ALLEGRO_KEY_MAX> m_key_state{ 0 };
		std::array<std::uint8_t, 8> m_mouse_state{ 0 };
		vec3f_t m_mouse_position{ 0.0f, 0.0f, 0.0f };
		vec3f_t m_mouse_delta{ 0.0f, 0.0f, 0.0f };
	};

	static auto initialize(app_t& app) -> bool
	{
		if (!allegro::initialize())
		{
			std::cerr << "Failed to initialize Allegro." << std::endl;
			return false;
		}

		al::set_new_display_flags(ALLEGRO_OPENGL | ALLEGRO_RESIZABLE);
		al::set_new_window_title("Fireworks Simulation");
		app.m_display = al::create_display(800, 600);
		if (!app.m_display)
		{
			std::cerr << "Failed to create display." << std::endl;
			return false;
		}

		std::int32_t refresh_rate = al::get_display_refresh_rate(app.m_display);
		if (refresh_rate <= 0)
		{
			refresh_rate = 60;
		}
		app.m_timer = al::create_timer(1.0 / static_cast<double>(refresh_rate));
		if (!app.m_timer)
		{
			std::cerr << "Failed to create timer." << std::endl;
			return false;
		}

		app.m_event_queue = al::create_event_queue();
		if (!app.m_event_queue)
		{
			std::cerr << "Failed to create event queue." << std::endl;
			return false;
		}

		al::register_event_source(app.m_event_queue, al::get_display_event_source(app.m_display));
		al::register_event_source(app.m_event_queue, al::get_timer_event_source(app.m_timer));
		al::register_event_source(app.m_event_queue, al::get_keyboard_event_source());
		al::register_event_source(app.m_event_queue, al::get_mouse_event_source());

		app.m_font = al::create_builtin_font();
		if (!app.m_font)
		{
			std::cerr << "Failed to create font." << std::endl;
			return false;
		}

		app.m_audio_stream = al::create_audio_stream(
			BUFFER_COUNT,
			SAMPLES_PER_BUFFER,
			SAMPLE_RATE,
			ALLEGRO::AUDIO_DEPTH_FLOAT32,
			ALLEGRO::CHANNEL_CONF_2
		);

		if (!app.m_audio_stream)
		{
			std::cerr << "Failed to create audio stream." << std::endl;
			return false;
		}

 		ALLEGRO::MIXER default_mixer = al::get_default_mixer();
		if (!default_mixer)
		{
			std::cerr << "Failed to get default mixer." << std::endl;
			return false;
		}

		al::attach_audio_stream_to_mixer(app.m_audio_stream, default_mixer);
		al::register_event_source(app.m_event_queue, al::get_audio_stream_event_source(app.m_audio_stream));

		app.m_particles = std::make_unique<particle::array_t>();
		if (!app.m_particles)
		{
			std::cerr << "Failed to allocate particle array." << std::endl;
			return false;
		}

		particle::clear(*app.m_particles);

		app.m_voices.assign(MAX_VOICES, sound_t{});

		return true;
	}

	static auto shutdown(app_t& app) -> void
	{
		if (app.m_font)
		{
			app.m_font.reset();
		}

		if (app.m_timer)
		{
			app.m_timer.reset();
		}

		if (app.m_event_queue)
		{
			app.m_event_queue.reset();
		}

		if (app.m_display)
		{
			app.m_display.reset();
		}

		allegro::shutdown();
	}

	static auto launch(app_t& app) -> void
	{
		std::random_device rd;
		std::mt19937 gen(rd());

		if (app.m_particles->m_count < MAX_PARTICLES)
		{
			vec3f_t position{ 0.0f, 0.0f, 0.0f };

			// randomize starting position within a certain range
			std::uniform_real_distribution<float> dis_x(-4.0f, 4.0f);
			std::uniform_real_distribution<float> dis_y(2.0f, 4.0f);
			std::uniform_int_distribution<std::int32_t> dis_color(0, static_cast<std::int32_t>(COLOR_COUNT) - 1);
			std::uniform_int_distribution<std::int32_t> dis_count(PARTICLE_COUNT_MIN, PARTICLE_COUNT_MAX);

			position.m_x = dis_x(gen);
			position.m_y = dis_y(gen);
			position.m_z = 0.0f;

			COLOR_ID color_id = static_cast<COLOR_ID>(dis_color(gen));
			size_t count = dis_count(gen);
			particle::explode_particles(*app.m_particles, position, count, color_id);

			float pan{ position.m_x / 4.0f }; // Assuming the x range is [-4, 4], normalize to [-1, 1]
			sound::trigger_explosion(app.m_voices, pan);
		}
	}

	static auto input(app_t& app) -> void
	{
		ALLEGRO::EVENT event{ 0 };

		while (al::is_event_queue_empty(app.m_event_queue) == false)
		{
			al::get_next_event(app.m_event_queue, event);

			switch (event.type)
			{
			case ALLEGRO::EVENT_TYPE_DISPLAY_CLOSE:
			{
				app.m_running = false;
			} break;
			case ALLEGRO::EVENT_TYPE_DISPLAY_RESIZE:
			{
				al::acknowledge_resize(app.m_display);
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_UP:
			{
				app.m_key_state[event.keyboard.keycode] = BUTTON_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_KEY_DOWN:
			{
				app.m_key_state[event.keyboard.keycode] = (BUTTON_PRESSED | BUTTON_CHANGED);
			} break;
			case ALLEGRO::EVENT_TYPE_MOUSE_BUTTON_UP:
			{
				app.m_mouse_state[event.mouse.button] = BUTTON_CHANGED;
			} break;
			case ALLEGRO::EVENT_TYPE_MOUSE_BUTTON_DOWN:
			{				
				app.m_mouse_state[event.mouse.button] = (BUTTON_PRESSED | BUTTON_CHANGED);
			} break;			
			case ALLEGRO::EVENT_TYPE_MOUSE_AXES:
			{
				vec3f_t& mouse_position = app.m_mouse_position;
				vec3f_t& mouse_delta = app.m_mouse_delta;

				mouse_delta.m_x = event.mouse.dx;
				mouse_delta.m_y = event.mouse.dy;
				mouse_delta.m_z = event.mouse.dz;
				mouse_position.m_x = event.mouse.x;
				mouse_position.m_y = event.mouse.y;
				mouse_position.m_z = event.mouse.z;
			} break;
			case ALLEGRO_EVENT_TIMER:
			{
				app.m_update = true;
			} break;
			case ALLEGRO_EVENT_AUDIO_STREAM_FRAGMENT:
			{
				float* buf = static_cast<float*>(al::get_audio_stream_fragment(app.m_audio_stream));
				if (buf) 
				{
					sound::fill_buffer(app.m_voices, buf, SAMPLES_PER_BUFFER);
					al::set_audio_stream_fragment(app.m_audio_stream, buf);
				}
			} break;
			default:
				break;
			}
		}
	}

	static auto update(app_t& app, float delta_time) -> void
	{

		if (app.m_key_state[ALLEGRO_KEY_ESCAPE] & BUTTON_CHANGED)
		{
			app.m_running = false;
			return;
		}

		if (app.m_key_state[ALLEGRO_KEY_F2] == BUTTON_CHANGED)
		{
			ALLEGRO::BITMAP target{ al::get_target_bitmap() };
			al::save_bitmap("screenshot.png", target);
			app.m_key_state[ALLEGRO_KEY_F2] = 0;
		}

		if (app.m_key_state[ALLEGRO_KEY_F11] == BUTTON_CHANGED)
		{
			app.m_fullscreen = !app.m_fullscreen;
			al::set_display_flag(app.m_display, ALLEGRO_FULLSCREEN_WINDOW, app.m_fullscreen);
			app.m_key_state[ALLEGRO_KEY_F11] = 0;
		}

		if (app.m_key_state[ALLEGRO_KEY_SPACE] == BUTTON_CHANGED ||
			app.m_mouse_state[ALLEGRO_MOUSE_BUTTON_LEFT] == BUTTON_CHANGED)
		{
			launch(app);
			app.m_key_state[ALLEGRO_KEY_SPACE] = 0;
			app.m_mouse_state[ALLEGRO_MOUSE_BUTTON_LEFT] = 0;
		}

		if (app.m_mouse_delta.m_z > 0.0f)
		{
			app.m_particles->m_distance_to_camera = std::clamp(app.m_particles->m_distance_to_camera - CAMERA_INCREMENT, MIN_CAMERA_DISTANCE, MAX_CAMERA_DISTANCE);
			app.m_mouse_delta.m_z = 0.0f;
		}
		else if (app.m_mouse_delta.m_z < 0.0f)
		{
			app.m_particles->m_distance_to_camera = std::clamp(app.m_particles->m_distance_to_camera + CAMERA_INCREMENT, MIN_CAMERA_DISTANCE, MAX_CAMERA_DISTANCE);
			app.m_mouse_delta.m_z = 0.0f;
		}

		for (size_t i = 0; i < app.m_particles->m_count; ++i)
		{
			particle_t& p = app.m_particles->m_particles[i];
		
			if (p.m_active)
			{
				particle::update(p, app.m_particles->m_distance_to_camera, delta_time);
			}
		}
		particle::consolidate_particles(*app.m_particles);
	}

	static auto render(app_t& app) -> void
	{
		al::clear_to_color(al::map_rgb(0, 0, 0));

		static float dz = 2.0f;

		for (size_t i = 0; i < app.m_particles->m_count; ++i)
		{
			const particle_t& p = app.m_particles->m_particles[i];
			float t = p.m_age / p.m_lifetime;
			ALLEGRO::COLOR color = color::get_color(p.m_color_id, t, p.can_shimmer, p.shimmer_phase);
			
			vec3f_t view = vec3::translate_z(vec3::rotate_xz(p.m_position, app.m_particles->m_camera_angle), app.m_particles->m_distance_to_camera);
			if (view.m_z < NEAR_PLANE)
			{
				continue;
			}

			vec2::render(vec2::screen(vec3::project(vec3::translate_z(view, dz))), PARTICLE_RADIUS, color);
		}

		al::draw_text(app.m_font, al::map_rgb(255, 255, 255), 10.0f, 10.0f, ALLEGRO_ALIGN_LEFT, "Press SPACE to launch fireworks");
		al::draw_textf(app.m_font, al::map_rgb(255, 255, 255), 10.0f, 30.0f, ALLEGRO_ALIGN_LEFT, "Active Particles: %zu", app.m_particles->m_count);
		al::flip_display();
	}

	static auto run(app_t& app) -> void
	{
		double last_update_time = al::get_time();
		al::start_timer(app.m_timer);
		while (app.m_running)
		{
			input(app);

			if (app.m_update)
			{
				app.m_update = false;

				double current_time = al::get_time();
				double elapsed_time = current_time - last_update_time;
				last_update_time = current_time;
				update(app, static_cast<float>(elapsed_time));
				render(app);
			}
		}

		al::stop_timer(app.m_timer);
	}
}

std::int32_t main(std::int32_t argc, char** argv)
{
	fireworks::app_t app;

	if (fireworks::initialize(app))
	{
		fireworks::run(app);
	}

	fireworks::shutdown(app);

	return 0;
}