#include "meta/headers.hpp"


/***********************************************************************
     * Camera
     * constructor

***********************************************************************/
ach::Camera::Camera(ach::Map *_map)
{
	map      = _map;
	follower = NULL;
	viewport = sf::FloatRect(SFML_RECT_ARG(0, 0, RENDER_LAYER_GAME_X, RENDER_LAYER_GAME_Y));
	view     = sf::View(viewport);
}



/***********************************************************************
     * Camera
     * destructor

***********************************************************************/
ach::Camera::~Camera()
{
}



/***********************************************************************
     * Camera
     * update

***********************************************************************/
void ach::Camera::update()
{
	if (!follower)
		return;

	if (!area.contains(follower->pos))
		set(map->findMapArea(follower->pos));

	SFML_RECT_LEFT(viewport) = round(follower->pos.x - RENDER_LAYER_GAME_X / 2.0f);
	SFML_RECT_TOP (viewport) = round(follower->pos.y - RENDER_LAYER_GAME_Y / 2.0f);

	SFML_RECT_LEFT(viewport) = interval_set(SFML_RECT_LEFT(viewport), SFML_RECT_LEFT(area), SFML_RECT_LEFT(area) + SFML_RECT_WIDTH (area) - SFML_RECT_WIDTH (viewport));
	SFML_RECT_TOP (viewport) = interval_set(SFML_RECT_TOP (viewport), SFML_RECT_TOP (area), SFML_RECT_TOP (area) + SFML_RECT_HEIGHT(area) - SFML_RECT_HEIGHT(viewport));

	view = sf::View(viewport);

	rm->setView(view);
}



/***********************************************************************
     * Camera
     * check

***********************************************************************/
bool ach::Camera::check(sf::Vector2f v, bool _area)
{
	if (_area) return area.contains(v);
	else       return viewport.contains(v);
}



/***********************************************************************
     * Camera
     * check

***********************************************************************/
bool ach::Camera::check(sf::FloatRect r, bool _area)
{
	if (_area) return SFML_RECT_INTERSECTS(area    , r);
	else       return SFML_RECT_INTERSECTS(viewport, r);
}



/***********************************************************************
     * Camera
     * follow

***********************************************************************/
void ach::Camera::follow(ach::Phys *phys)
{
	follower = phys;

	update();
}



/***********************************************************************
     * Camera
     * set

***********************************************************************/
void ach::Camera::set(ach::MapArea *_area)
{
	area = _area->rect;

	map->viewport(_area);
}
