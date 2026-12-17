#include "meta/headers.hpp"


/***********************************************************************
     * App
     * constructor

***********************************************************************/
ach::App::App()
{
	isRunning = true;
	isFocused = true;
	isIgnored = false;

	window    = NULL;
	state     = NULL;

	stateCurr = ach::GameState::gsNone;

	logger    = new ach::Log();
	checksum  = new ach::Checksum();
	dm        = new ach::Datamodel();
	db        = new ach::Database();

	settings  = new ach::Settings();
	theme     = new ach::Theme();
	records   = new ach::Records();
	cache     = new ach::Cache();
	joystick  = new ach::Joystick();
	ctrl      = new ach::ControlPad();
	notify    = new ach::Notification();

	lm        = new ach::LanguageManager();
	rm        = new ach::RenderManager();
	mm        = new ach::MusicManager();
	sm        = new ach::SoundManager();
	tm        = new ach::TimeManager();
	pm        = new ach::PlatformManager();

	stars     = new ach::ParticleSystemStars(RENDER_LAYER_BG_X, RENDER_LAYER_BG_Y, 70);

	rm->initLayer(ach::RenderLayer::rlBG    , RENDER_LAYER_BG_X  , RENDER_LAYER_BG_Y  , settings->isSmooth());
	rm->initLayer(ach::RenderLayer::rlGame  , RENDER_LAYER_GAME_X, RENDER_LAYER_GAME_Y, settings->isSmooth());
	rm->initLayer(ach::RenderLayer::rlEffect, RENDER_LAYER_GAME_X, RENDER_LAYER_GAME_Y, settings->isSmooth());
	rm->initLayer(ach::RenderLayer::rlFront , RENDER_LAYER_GAME_X, RENDER_LAYER_GAME_Y, settings->isSmooth());
	rm->initLayer(ach::RenderLayer::rlGUI   , RENDER_LAYER_GUI_X , RENDER_LAYER_GUI_Y , settings->isSmooth());

	db->load();
	tm->init();
	records->init();

	create();
	resize();

	stars->realtime = true;
	stars->layer    = ach::RenderLayer::rlBG;

	lm->check();
	lm->refresh();
	theme->refresh();
	cache->create();
	notify->init();

	stateSet(ach::GameState::gsStart);
}



/***********************************************************************
     * App
     * destructor

***********************************************************************/
ach::App::~App()
{
	delete checksum;
	delete settings;
	delete theme;
	delete cache;
	delete records;
	delete stars;
	delete db;
	delete state;
	delete window;
	delete logger;
	delete joystick;
	delete ctrl;
	delete notify;

	delete lm;
	delete rm;
	delete mm;
	delete sm;
	delete tm;
	delete pm;
	delete dm;
}



/***********************************************************************
     * App
     * update

***********************************************************************/
void ach::App::update()
{
	tm->update();

	isFocused = window->hasFocus();
	isRunning = window->isOpen();

	events();
	stateSwitch();

	if (!isFocused)
		return;

	window->clear();
	rm->clear();
	rm->reset();

	records->sync();
	joystick->update();
	ctrl->update();
	state->update();
	notify->update();

	pm->update();
	mm->update();
	sm->update();

	rm->display(window);
	window->display();
}



/***********************************************************************
     * App
     * events

***********************************************************************/
void ach::App::events()
{
	SFML_EVENT_DECL e;

	while (SFML_EVENT_POLL(window, e))
		event(e);

	isIgnored = false;
}



/***********************************************************************
     * App
     * event

***********************************************************************/
void ach::App::event(SFML_EVENT_DECL e)
{
	if (SFML_EVENT_CHECK(e, sf::Event::Closed))
		window->close();

	if (SFML_EVENT_CHECK(e, sf::Event::Resized))
		resize();

	if (SFML_EVENT_CHECK(e, sf::Event::JoystickConnected))
	{
		ach::EventJoystick s;

		SFML_EVENT_FILL_JOYSTICK(e, s, sf::Event::JoystickConnected);

		joystick->connection(s.id, true);
	}

	if (SFML_EVENT_CHECK(e, sf::Event::JoystickDisconnected))
	{
		ach::EventJoystick s;

		SFML_EVENT_FILL_JOYSTICK(e, s, sf::Event::JoystickDisconnected);

		joystick->connection(s.id, false);
	}

	if (state && !isIgnored)
		state->event(e);
}



/***********************************************************************
     * App
     * resize

***********************************************************************/
void ach::App::resize()
{
	settings->setWindowSize(window->getSize());
	rm->resize(window);
}



/***********************************************************************
     * App
     * stateSet

***********************************************************************/
void ach::App::stateSet(ach::GameState s)
{
	stateNext = s;
}



/***********************************************************************
     * App
     * stateSwitch

***********************************************************************/
void ach::App::stateSwitch()
{
	if (stateCurr == stateNext)
		return;

	if (stateCurr != ach::GameState::gsNone)
		delete state;

	stateCurr = stateNext;

	ctrl->reset();

	switch (stateCurr)
	{
		case ach::GameState::gsNone   : state = NULL                   ; return;
		case ach::GameState::gsStart  : state = new ach::StateStart  (); return;
		case ach::GameState::gsMenu   : state = new ach::StateMenu   (); return;
		case ach::GameState::gsGame   : state = new ach::StateGame   (); return;
		case ach::GameState::gsCredits: state = new ach::StateCredits(); return;
		case ach::GameState::gsFinish : state = new ach::StateFinish (); return;
		case ach::GameState::gsEnd    : state = new ach::StateEnd    (); return;
	}

	state->translate();
	state->style();
}



/***********************************************************************
     * App
     * mouse

***********************************************************************/
void ach::App::mouse(bool visible)
{
	window->setMouseCursorVisible(visible);
}



/***********************************************************************
     * App
     * ignore

***********************************************************************/
void ach::App::ignore()
{
	isIgnored = true;
}



/***********************************************************************
     * App
     * create

***********************************************************************/
void ach::App::create()
{
	if (window)
		delete window;

	sf::Image icon = db->getSprite(json_object_get_branch_string(dm->data, "Meta.GFX.UI.Icon"))->spr->tex->copyToImage();

	window = new sf::RenderWindow(settings->getWindowMode(),
	                              PROJECT_NAME " v" PROJECT_VERS,
	                              SFML_WINDOW_STYLE(settings->isFullscreen()));

	window->setMouseCursorVisible(true);
	window->setFramerateLimit(settings->getFrameRate());
	window->setVerticalSyncEnabled(true);
	window->setPosition(settings->getWindowPosition());
	window->setIcon(SFML_VECTOR_ARG(icon.getSize().x, icon.getSize().y), icon.getPixelsPtr());

	rm->resize(window);
}
