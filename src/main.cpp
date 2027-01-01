import fireworks;

namespace fireworks
{
	struct app_t
	{
		ALLEGRO::DISPLAY m_display{ nullptr };
		ALLEGRO::EVENT_QUEUE m_event_queue{ nullptr };
		ALLEGRO::TIMER m_timer{ nullptr };
		ALLEGRO::FONT m_font{ nullptr };
		std::unique_ptr<particle::array_t> m_particles;
		bool m_running{ true };
		bool m_update{ true };
		bool m_fullscreen{ false };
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

		app.m_particles = std::make_unique<particle::array_t>();
		if (!app.m_particles)
		{
			std::cerr << "Failed to allocate particle array." << std::endl;
			return false;
		}

		particle::clear(*app.m_particles);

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

	static auto input(app_t& app) -> void
	{
		ALLEGRO_EVENT event{ 0 };

		while (al::is_event_queue_empty(app.m_event_queue) == false)
		{
			al::get_next_event(app.m_event_queue, event);

			switch (event.type)
			{
			case ALLEGRO_EVENT_DISPLAY_CLOSE:
			{
				app.m_running = false;
			} break;
			case ALLEGRO_EVENT_DISPLAY_RESIZE:
			{
				al::acknowledge_resize(app.m_display);
			} break;
			case ALLEGRO_EVENT_KEY_DOWN:
			{
				if (event.keyboard.keycode == ALLEGRO::KEY_ESCAPE)
				{
					app.m_running = false;
				}

				if (event.keyboard.keycode == ALLEGRO::KEY_SPACE)
				{
					std::random_device rd;
					std::mt19937 gen(rd());

					if (app.m_particles->m_count < MAX_PARTICLES)
					{
						vec3f_t position{0.0f, 0.0f, 0.0f};

						std::int32_t width = al::get_display_width(app.m_display);
						std::int32_t height = al::get_display_height(app.m_display);

						float half_width = static_cast<float>(width) / 2.0f;
						float half_height = static_cast<float>(height) / 2.0f;

						// randomize starting position within a certain range
						std::uniform_real_distribution<float> dis_x(-half_width, half_width);
						std::uniform_real_distribution<float> dis_y(-half_height, half_height);
						std::uniform_int_distribution<std::int32_t> dis_color(0, static_cast<std::int32_t>(COLOR_COUNT) - 1);
						std::uniform_int_distribution<std::int32_t> dis_count(PARTICLE_COUNT_MIN, PARTICLE_COUNT_MAX);

						position.m_x = dis_x(gen);
						position.m_y = dis_y(gen); // Start above the screen
						position.m_z = 0.0f;

						COLOR_ID color_id = static_cast<COLOR_ID>(dis_color(gen));
						size_t count = dis_count(gen);
						particle::explode_particles(*app.m_particles, position, count, color_id);
					}
				}
			} break;
			case ALLEGRO_EVENT_KEY_UP:
			{
				if (event.keyboard.keycode == ALLEGRO::KEY_F2)
				{
					al::save_bitmap("screenshot.png", al::get_backbuffer(app.m_display));
				}

				if (event.keyboard.keycode == ALLEGRO::KEY_F11)
				{
					app.m_fullscreen = !app.m_fullscreen;					

					al::set_display_flag(app.m_display, ALLEGRO_FULLSCREEN_WINDOW, app.m_fullscreen);
				}
			} break;
			case ALLEGRO_EVENT_TIMER:
			{
				app.m_update = true;
			} break;
			default:
				break;
			}
		}
	}

	static auto update(app_t& app, float delta_time) -> void
	{
		for (size_t i = 0; i < app.m_particles->m_count; ++i)
		{
			particle_t& p = app.m_particles->m_particles[i];
		
			if (p.m_active)
			{
				particle::update(p, delta_time);
			}
		}

		particle::consolidate_particles(*app.m_particles);
	}

	static auto render(app_t& app) -> void
	{
		al::clear_to_color(al::map_rgb(0, 0, 0));

		ALLEGRO::TRANSFORM current_transform{ 0 };
		ALLEGRO::TRANSFORM transform{ 0 };

		al::copy_transform(current_transform, al::get_current_transform());

		al::identity_transform(transform);
		al::translate_transform(transform, al::get_display_width(app.m_display) / 2.0f, al::get_display_height(app.m_display) / 2.0f);
		al::use_transform(transform);
		particle::render_particles(*app.m_particles, PARTICLE_RADIUS);
		al::use_transform(current_transform);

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