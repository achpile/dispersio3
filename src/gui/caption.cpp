#include "meta/headers.hpp"


/***********************************************************************
     * Caption
     * constructor

***********************************************************************/
ach::Caption::Caption(sf::String caption)
{
	fader.set(2.0f);

	tex = new sf::RenderTexture();

	sf::Text *text = new sf::Text(SFML_TEXT_ARG(*theme->credits->font), theme->credits->size * 2);

	text->setString(caption);
	text->setFillColor(sf::Color::White);
	text->setOutlineColor(sf::Color::Black);
	text->setOutlineThickness(3.0f);
	text->setPosition(sf::Vector2f((RENDER_LAYER_GUI_X - SFML_RECT_WIDTH(text->getGlobalBounds())) / 2.0f, GUI_MAP_CAPTION_Y));

	SFML_RENDERTEXTURE_INIT(tex, RENDER_LAYER_GUI_X, RENDER_LAYER_GUI_Y);

	tex->setSmooth(false);
	tex->setRepeated(false);
	tex->setActive(true);
	tex->clear(sf::Color::Transparent);
	tex->draw(*text);
	tex->display();

	spr = new sf::Sprite(tex->getTexture());

	delete text;
}



/***********************************************************************
     * Caption
     * destructor

***********************************************************************/
ach::Caption::~Caption()
{
	delete spr;
	delete tex;
}



/***********************************************************************
     * Caption
     * update

***********************************************************************/
void ach::Caption::update()
{
	if (!fader.update())
		return;

	spr->setColor(sf::Color(255, 255, 255, 255 * ((fader.value > 1.0f) ? 1 : fader.value)));
}



/***********************************************************************
     * Caption
     * render

***********************************************************************/
void ach::Caption::render()
{
	if (!fader.active())
		return;

	rm->draw(spr, ach::RenderLayer::rlGUI);
}
