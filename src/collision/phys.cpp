#include "meta/headers.hpp"


/***********************************************************************
     * Phys
     * update

***********************************************************************/
void ach::Phys::update()
{
	vel += acc * tm->get();
	pos += vel * tm->get();

	calc();
}



/***********************************************************************
     * Phys
     * calc

***********************************************************************/
void ach::Phys::calc()
{
	SFML_RECT_LEFT(rect) = pos.x - SFML_RECT_WIDTH (rect) / 2.0f;
	SFML_RECT_TOP (rect) = pos.y - SFML_RECT_HEIGHT(rect) / 2.0f;
}



/***********************************************************************
     * Phys
     * init

***********************************************************************/
void ach::Phys::init(sf::Vector2f _size)
{
	size = _size;
	rect = sf::FloatRect(sf::Vector2f(0.0f, 0.0f), size);

	reset();
}



/***********************************************************************
     * Phys
     * init

***********************************************************************/
void ach::Phys::init(sf::FloatRect _rect)
{
	rect = _rect;
	size = rect_size(rect);
	pos  = rect_center(rect);

	reset();
}



/***********************************************************************
     * Phys
     * resize

***********************************************************************/
void ach::Phys::resize(sf::Vector2f _size)
{
	size = _size;

	SFML_RECT_WIDTH (rect) = size.x;
	SFML_RECT_HEIGHT(rect) = size.y;

	reset();
}



/***********************************************************************
     * Phys
     * reset

***********************************************************************/
void ach::Phys::reset()
{
	acc = sf::Vector2f(0.0f, 0.0f);
	vel = sf::Vector2f(0.0f, 0.0f);

	slope    = 0.0f;
	sloped   = 0.0f;
	water    = 0.0f;
	gravity  = 1;

	grounded = true;
	moving   = false;
	jumpdown = false;
	bounce   = false;

	calc();
}
