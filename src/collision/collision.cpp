#include "meta/headers.hpp"


/***********************************************************************
     * Collision
     * constructor

***********************************************************************/
ach::Collision::Collision()
{
}



/***********************************************************************
     * Collision
     * destructor

***********************************************************************/
ach::Collision::~Collision()
{
	list_delete(lines);

	for (int i = 0; i < size.x; i++)
	{
		for (int j = 0; j < size.y; delete quad[i][j++]);
		delete quad[i];
	}

	delete quad;
}



/***********************************************************************
     * Collision
     * split

***********************************************************************/
void ach::Collision::split(sf::Vector2i _size)
{
	sf::FloatRect area;

	SFML_RECT_WIDTH (area) = PHYS_AREA_WIDTH;
	SFML_RECT_HEIGHT(area) = PHYS_AREA_HEIGHT;

	size.x = ceil((float)_size.x / SFML_RECT_WIDTH (area));
	size.y = ceil((float)_size.y / SFML_RECT_HEIGHT(area));
	quad   = new ach::Quadrant**[size.x];

	for (int x = 0; x < size.x; x++)
	{
		quad[x] = new ach::Quadrant*[size.y];

		for (int y = 0; y < size.y; y++)
		{
			quad[x][y] = new ach::Quadrant();

			SFML_RECT_LEFT(area) = SFML_RECT_WIDTH (area) * x;
			SFML_RECT_TOP (area) = SFML_RECT_HEIGHT(area) * y;

			list_foreach(lines)
				if (collision_box_vs_line(area, lines[i]->line, NULL, NULL))
					quad[x][y]->lines.push_back(lines[i]);
		}
	}
}



/***********************************************************************
     * Collision
     * fill

***********************************************************************/
void ach::Collision::fill(std::vector<ach::PhysLine*> *list, long filter, sf::FloatRect *rect)
{
	list->clear();

	sf::Vector2i from;
	sf::Vector2i to;

	from.x = floor((SFML_RECT_P_LEFT(rect)) / PHYS_AREA_WIDTH );
	from.y = floor((SFML_RECT_P_TOP (rect)) / PHYS_AREA_HEIGHT);

	to.x = ceil((SFML_RECT_P_LEFT(rect) + SFML_RECT_P_WIDTH (rect)) / PHYS_AREA_WIDTH );
	to.y = ceil((SFML_RECT_P_TOP (rect) + SFML_RECT_P_HEIGHT(rect)) / PHYS_AREA_HEIGHT);

	from.x = std::max(from.x, 0);
	from.y = std::max(from.y, 0);

	to.x = std::min(to.x, size.x);
	to.y = std::min(to.y, size.y);

	for (int x = from.x; x < to.x; x++)
		for (int y = from.y; y < to.y; y++)
			quad[x][y]->fill(list, filter);

	list->erase(std::unique(list->begin(), list->end()), list->end());
}



/***********************************************************************
     * Collision
     * sort

***********************************************************************/
void ach::Collision::sort(std::vector<ach::PhysLine*> *list, long filter, ach::Phys *phys)
{
	list_foreach(*list)
		(*list)[i]->check(phys, filter);

	sort(list);
}



/***********************************************************************
     * Collision
     * sort

***********************************************************************/
void ach::Collision::sort(std::vector<ach::PhysLine*> *list, long filter, ach::Line *line)
{
	list_foreach(*list)
		(*list)[i]->check(line, filter);

	sort(list);
}



/***********************************************************************
     * Collision
     * sort

***********************************************************************/
void ach::Collision::sort(std::vector<ach::PhysLine*> *list)
{
	list->erase(std::remove_if(list->begin(), list->end(), ach::PhysLine::remove), list->end());

	std::sort(list->begin(), list->end(), ach::PhysLine::sort);
}
