#include "meta/headers.hpp"


/***********************************************************************
     * Sprite
     * constructor

***********************************************************************/
ach::Sprite::Sprite(const char *filename, bool repeated, bool centered)
{
	sfml_load_texture(&tex, filename);

	tex->setSmooth(false);
	tex->setRepeated(repeated);

	spr  = new sf::Sprite(*tex);
	size = sf::Vector2f(tex->getSize());

	if (centered)
		spr->setOrigin(size / 2.0f);
}



/***********************************************************************
     * Sprite
     * destructor

***********************************************************************/
ach::Sprite::~Sprite()
{
	delete spr;
	delete tex;
}
