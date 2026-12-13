#include "meta/headers.hpp"


/***********************************************************************
     * Menu
     * constructor

***********************************************************************/
ach::Menu::Menu(void *_context, ach::Callback _callback, ach::MenuTheme *_theme)
{
	box      = new ach::RectangleShape();
	binder   = new ach::ControlPad();
	text     = new sf::Text(SFML_TEXT_ARG(*_theme->text->font));
	binding  = NULL;

	index    = 0;
	lines    = 0;
	width    = 0;
	height   = 0;
	enabled  = false;
	context  = _context;
	callback = _callback;
	padding  = sf::Vector2f(MENU_PADDING, MENU_PADDING);

	box->setOutlineThickness(MENU_THICKNESS);

	if (!context)
		context = this;

	style(_theme);
}



/***********************************************************************
     * Menu
     * destructor

***********************************************************************/
ach::Menu::~Menu()
{
	delete text;
	delete box;
	delete binder;

	clear();
}



/***********************************************************************
     * Menu
     * update

***********************************************************************/
void ach::Menu::update()
{
}



/***********************************************************************
     * Menu
     * render

***********************************************************************/
void ach::Menu::render()
{
	rm->draw(box, ach::RenderLayer::rlGUI);

	if (!enabled)
		return;

	list_foreach(current->items)
	{
		printItem(current->items[i]->caption, i);
		current->items[i]->render(i);
	}

	printCaption();
	printSelector();
}



/***********************************************************************
     * Menu
     * event

***********************************************************************/
void ach::Menu::event(SFML_EVENT_DECL e)
{
	if (!enabled)
		return;


	if (SFML_EVENT_CHECK(e, sf::Event::MouseMoved))
	{
		ach::EventMouse s;

		SFML_EVENT_FILL_MOUSE_MOVE(e, s, sf::Event::MouseMoved);

		hover(rm->transform(ach::RenderLayer::rlGUI, sf::Vector2f(s.pos)));
	}


	if (SFML_EVENT_CHECK(e, sf::Event::MouseButtonReleased))
	{
		ach::EventMouse s;

		SFML_EVENT_FILL_MOUSE_CLICK(e, s, sf::Event::MouseButtonReleased)

		if ((s.button == sf::Mouse::Button::Left) || (s.button == sf::Mouse::Button::Right))
			click(rm->transform(ach::RenderLayer::rlGUI, sf::Vector2f(s.pos)), s.button == sf::Mouse::Button::Left);
	}


	if (SFML_EVENT_CHECK(e, sf::Event::KeyPressed))
	{
		ach::EventKeyboard s;

		SFML_EVENT_FILL_KEYBOARD(e, s, sf::Event::KeyPressed);

		if (binding)
			binding->bind(s.key);
	}


	if (SFML_EVENT_CHECK(e, sf::Event::JoystickButtonPressed))
	{
		ach::EventJoystick s;

		SFML_EVENT_FILL_JOYSTICK_BUTTON(e, s, sf::Event::JoystickButtonPressed)

		if (binding)
			binding->bind(joystick->action(s.button));
	}


	if (SFML_EVENT_CHECK(e, sf::Event::JoystickMoved))
	{
		ach::EventJoystick s;

		SFML_EVENT_FILL_JOYSTICK_AXIS(e, s, sf::Event::JoystickMoved)

		if (binding)
			binding->bind(joystick->action(s.axis, s.value));
	}
}



/***********************************************************************
     * Menu
     * translate

***********************************************************************/
void ach::Menu::translate()
{
	list_foreach(items)
		items[i]->translate();
}



/***********************************************************************
     * Menu
     * style

***********************************************************************/
void ach::Menu::style(ach::MenuTheme *_theme)
{
	theme = _theme;

	text->setFont(*theme->text->font);
	text->setFillColor(theme->text->color);

	box->style(theme->box);

	sfxBlip = theme->blip;
	sfxBack = theme->back;
	sfxPick = theme->pick;

	list_foreach(items)
		items[i]->style();

	calculate();
}
