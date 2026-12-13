#include "meta/headers.hpp"


/***********************************************************************
     * rect_pos

***********************************************************************/
sf::Vector2f rect_pos(sf::FloatRect r)
{
	return rect_lt(r);
}



/***********************************************************************
     * rect_size

***********************************************************************/
sf::Vector2f rect_size(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_WIDTH(r), SFML_RECT_HEIGHT(r));
}



/***********************************************************************
     * rect_center

***********************************************************************/
sf::Vector2f rect_center(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_LEFT(r) + SFML_RECT_WIDTH(r) / 2.0f, SFML_RECT_TOP(r) + SFML_RECT_HEIGHT(r) / 2.0f);
}



/***********************************************************************
     * rect_place

***********************************************************************/
sf::Vector2f rect_place(sf::FloatRect r, sf::FloatRect p)
{
	return sf::Vector2f(SFML_RECT_LEFT(r) + SFML_RECT_WIDTH(r) / 2.0f, SFML_RECT_TOP(r) + SFML_RECT_HEIGHT(r) - SFML_RECT_HEIGHT(p) / 2.0f);
}



/***********************************************************************
     * rect_lt

***********************************************************************/
sf::Vector2f rect_lt(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_LEFT(r), SFML_RECT_TOP(r));
}



/***********************************************************************
     * rect_rt

***********************************************************************/
sf::Vector2f rect_rt(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_LEFT(r) + SFML_RECT_WIDTH(r), SFML_RECT_TOP(r));
}



/***********************************************************************
     * rect_lb

***********************************************************************/
sf::Vector2f rect_lb(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_LEFT(r), SFML_RECT_TOP(r) + SFML_RECT_HEIGHT(r));
}



/***********************************************************************
     * rect_rb

***********************************************************************/
sf::Vector2f rect_rb(sf::FloatRect r)
{
	return sf::Vector2f(SFML_RECT_LEFT(r) + SFML_RECT_WIDTH(r), SFML_RECT_TOP(r) + SFML_RECT_HEIGHT(r));
}



/***********************************************************************
     * rect_value

***********************************************************************/
float rect_value(sf::FloatRect r, ach::Direction d)
{
	switch (d)
	{
		case ach::Direction::dUp   : return SFML_RECT_TOP(r);
		case ach::Direction::dDown : return SFML_RECT_TOP(r) + SFML_RECT_HEIGHT(r);
		case ach::Direction::dLeft : return SFML_RECT_LEFT(r);
		case ach::Direction::dRight: return SFML_RECT_LEFT(r) + SFML_RECT_WIDTH(r);
		case ach::Direction::dCount: return 0.0f;
	}

	return 0.0f;
}



/***********************************************************************
     * rect_line

***********************************************************************/
ach::Line rect_line(sf::FloatRect r, ach::Direction d)
{
	ach::Line l;

	switch (d)
	{
		case ach::Direction::dUp:
			l.a = rect_lt(r);
			l.b = rect_rt(r);
			break;

		case ach::Direction::dDown:
			l.a = rect_lb(r);
			l.b = rect_rb(r);
			break;

		case ach::Direction::dLeft:
			l.a = rect_lt(r);
			l.b = rect_lb(r);
			break;

		case ach::Direction::dRight:
			l.a = rect_rt(r);
			l.b = rect_rb(r);
			break;

		case ach::Direction::dCount:
			break;
	}

	l.calc();

	return l;
}
