#ifndef __FRAMEWORK_MISC_COMPAT
#define __FRAMEWORK_MISC_COMPAT


namespace ach
{
	struct EventMouse
	{
		sf::Vector2i      pos;
		sf::Mouse::Button button;
	};


	struct EventKeyboard
	{
		sf::Keyboard::Key key;
	};


	struct EventJoystick
	{
		sf::Joystick::Axis axis;

		int   id;
		int   button;
		float value;
	};
}



/***********************************************************************
     * SFML_NODISCARD

***********************************************************************/
#if SFML_VERSION_MAJOR == 3
#pragma GCC diagnostic ignored "-Wunused-result"
#endif



/***********************************************************************
     * SFML_RECT

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_RECT_LEFT(r)   (r.left)
#define SFML_RECT_TOP(r)    (r.top)
#define SFML_RECT_WIDTH(r)  (r.width)
#define SFML_RECT_HEIGHT(r) (r.height)

#define SFML_RECT_P_LEFT(r)   (r->left)
#define SFML_RECT_P_TOP(r)    (r->top)
#define SFML_RECT_P_WIDTH(r)  (r->width)
#define SFML_RECT_P_HEIGHT(r) (r->height)

#define SFML_RECT_INTERSECTS(r1, r2) r1.intersects(r2)
#define SFML_RECT_INTERSECTION(r1, r2, i) r1.intersects(r2, i)
#elif SFML_VERSION_MAJOR == 3
#define SFML_RECT_LEFT(r)   (r.position.x)
#define SFML_RECT_TOP(r)    (r.position.y)
#define SFML_RECT_WIDTH(r)  (r.size.x)
#define SFML_RECT_HEIGHT(r) (r.size.y)

#define SFML_RECT_P_LEFT(r)   (r->position.x)
#define SFML_RECT_P_TOP(r)    (r->position.y)
#define SFML_RECT_P_WIDTH(r)  (r->size.x)
#define SFML_RECT_P_HEIGHT(r) (r->size.y)

#define SFML_RECT_INTERSECTS(r1, r2) r1.findIntersection(r2).has_value()
#define SFML_RECT_INTERSECTION(r1, r2, i) i = *r1.findIntersection(r2)
#endif



/***********************************************************************
     * SFML_ARG

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_RECT_ARG(l, t, w, h)  l, t ,  w, h
#define SFML_VECTOR_ARG(x, y)      x, y
#define SFML_ANGLE_ARG(a)          a
#define SFML_TEXT_ARG(f)           "", f
#elif SFML_VERSION_MAJOR == 3
#define SFML_RECT_ARG(l, t, w, h) {l, t}, {w, h}
#define SFML_VECTOR_ARG(x, y)     {x, y}
#define SFML_ANGLE_ARG(a)          sf::degrees(a)
#define SFML_TEXT_ARG(f)           f, ""
#endif



/***********************************************************************
     * SFML_RENDERTEXTURE_INIT

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_RENDERTEXTURE_INIT(t, w, h) t->create(w, h)
#elif SFML_VERSION_MAJOR == 3
#define SFML_RENDERTEXTURE_INIT(t, w, h) t->resize(sf::Vector2u(w, h))
#endif



/***********************************************************************
     * SFML_SPRITE_GET_TEXTURE

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_SPRITE_GET_TEXTURE(s) s->getTexture()
#elif SFML_VERSION_MAJOR == 3
#define SFML_SPRITE_GET_TEXTURE(s) &s->getTexture()
#endif



/***********************************************************************
     * SFML_FONT_LOAD

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_FONT_LOAD(f, p) (f)->loadFromFile(p)
#define SFML_FONT_MEMORY(f, b, s) (f)->loadFromMemory(b, s)
#elif SFML_VERSION_MAJOR == 3
#define SFML_FONT_LOAD(f, p) (f)->openFromFile(p)
#define SFML_FONT_MEMORY(f, b, s) (f)->openFromMemory(b, s)
#endif



/***********************************************************************
     * SFML_MUSIC_LOOP

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_MUSIC_LOOP(m, l) m->setLoop(l)
#elif SFML_VERSION_MAJOR == 3
#define SFML_MUSIC_LOOP(m, l) m->setLooping(l)
#endif



/***********************************************************************
     * SFML_WINDOW_STYLE

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_WINDOW_STYLE(b) (b ? sf::Style::Fullscreen : sf::Style::Default)
#elif SFML_VERSION_MAJOR == 3
#define SFML_WINDOW_STYLE(b) sf::Style::Default, (b ? sf::State::Fullscreen : sf::State::Windowed)
#endif



/***********************************************************************
     * SFML_VIDEOMODE

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_VIDEOMODE_WIDTH(v)  v.width
#define SFML_VIDEOMODE_HEIGHT(v) v.height
#elif SFML_VERSION_MAJOR == 3
#define SFML_VIDEOMODE_WIDTH(v)  v.size.x
#define SFML_VIDEOMODE_HEIGHT(v) v.size.y
#endif



/***********************************************************************
     * SFML_KEY

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_KEY_SEMICOLON sf::Keyboard::Key::SemiColon
#define SFML_KEY_BACKSLASH sf::Keyboard::Key::BackSlash
#define SFML_KEY_BACKSPACE sf::Keyboard::Key::BackSpace
#define SFML_KEY_QUOTE     sf::Keyboard::Key::Quote
#define SFML_KEY_TILDE     sf::Keyboard::Key::Tilde
#define SFML_KEY_DASH      sf::Keyboard::Key::Dash
#define SFML_KEY_RETURN    sf::Keyboard::Key::Return
#elif SFML_VERSION_MAJOR == 3
#define SFML_KEY_SEMICOLON sf::Keyboard::Key::Semicolon
#define SFML_KEY_BACKSLASH sf::Keyboard::Key::Backslash
#define SFML_KEY_BACKSPACE sf::Keyboard::Key::Backspace
#define SFML_KEY_QUOTE     sf::Keyboard::Key::Apostrophe
#define SFML_KEY_TILDE     sf::Keyboard::Key::Grave
#define SFML_KEY_DASH      sf::Keyboard::Key::Hyphen
#define SFML_KEY_RETURN    sf::Keyboard::Key::Enter
#endif



/***********************************************************************
     * SFML_EVENT_DECL

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_DECL sf::Event
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_DECL std::optional<sf::Event>
#endif



/***********************************************************************
     * SFML_EVENT_POLL

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_POLL(w, e) w->pollEvent(e)
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_POLL(w, e) (e = w->pollEvent())
#endif



/***********************************************************************
     * SFML_EVENT_CHECK

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_CHECK(e, t) e.type == t
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_CHECK(e, t) e->is<t>()
#endif



/***********************************************************************
     * SFML_EVENT_FILL_MOUSE_MOVE

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_MOUSE_MOVE(e, s, t)  \
	{                                        \
		s.pos = sf::Vector2i(e.mouseMove.x,  \
		                     e.mouseMove.y); \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_MOUSE_MOVE(e, s, t)  \
	{                                        \
		t *_tmp = e->getIf<t>();             \
		                                     \
		if (_tmp)                            \
			s.pos = _tmp->position;          \
	}
#endif



/***********************************************************************
     * SFML_EVENT_FILL_MOUSE_CLICK

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_MOUSE_CLICK(e, s, t)   \
	{                                          \
		s.pos = sf::Vector2i(e.mouseButton.x,  \
		                     e.mouseButton.y); \
		s.button = e.mouseButton.button;       \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_MOUSE_CLICK(e, s, t)  \
	{                                         \
		t *_tmp  = e->getIf<t>();             \
		                                      \
		if (_tmp) {                           \
			s.pos    = _tmp->position;        \
			s.button = _tmp->button;          \
		}                                     \
	}
#endif



/***********************************************************************
     * SFML_EVENT_FILL_KEYBOARD

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_KEYBOARD(e, s, t) \
	{                                     \
		s.key = e.key.code;               \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_KEYBOARD(e, s, t) \
	{                                     \
		t *_tmp  = e->getIf<t>();         \
		                                  \
		if (_tmp)                         \
			s.key = _tmp->code;           \
	}
#endif



/***********************************************************************
     * SFML_EVENT_FILL_JOYSTICK_BUTTON

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_JOYSTICK_BUTTON(e, s, t) \
	{                                            \
		s.id     = e.joystickButton.joystickId;  \
		s.button = e.joystickButton.button;      \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_JOYSTICK_BUTTON(e, s, t) \
	{                                            \
		t *_tmp  = e->getIf<t>();                \
		                                         \
		if (_tmp)                                \
		{                                        \
			s.id     = _tmp->joystickId;         \
			s.button = _tmp->button;             \
		}                                        \
	}
#endif



/***********************************************************************
     * SFML_EVENT_FILL_JOYSTICK_AXIS

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_JOYSTICK_AXIS(e, s, t) \
	{                                          \
		s.id    = e.joystickMove.joystickId;   \
		s.axis  = e.joystickMove.axis;         \
		s.value = e.joystickMove.position;     \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_JOYSTICK_AXIS(e, s, t) \
	{                                          \
		t *_tmp  = e->getIf<t>();              \
		                                       \
		if (_tmp)                              \
		{                                      \
			s.id    = _tmp->joystickId;        \
			s.axis  = _tmp->axis;              \
			s.value = _tmp->position;          \
		}                                      \
	}
#endif



/***********************************************************************
     * SFML_EVENT_FILL_JOYSTICK

***********************************************************************/
#if   SFML_VERSION_MAJOR == 2
#define SFML_EVENT_FILL_JOYSTICK(e, s, t)    \
	{                                        \
		s.id = e.joystickConnect.joystickId; \
	}
#elif SFML_VERSION_MAJOR == 3
#define SFML_EVENT_FILL_JOYSTICK(e, s, t)    \
	{                                        \
		t *_tmp  = e->getIf<t>();            \
		                                     \
		if (_tmp)                            \
			s.id = _tmp->joystickId;         \
	}
#endif


#endif
