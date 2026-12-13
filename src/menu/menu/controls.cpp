#include "meta/headers.hpp"


/***********************************************************************
     * Menu
     * controls

***********************************************************************/
void ach::Menu::controls()
{
	if (!enabled)
		return;

	if (binding)
	{
		if (ctrl->keys[ach::ControlAction::caMenu ].pressed &&
		    ctrl->keys[ach::ControlAction::caMenu ].get(!binding->keyboard))
			binding->cancel();

		return;
	}

	if (ctrl->keys[ach::ControlAction::caUp   ].pressed) move(-1);
	if (ctrl->keys[ach::ControlAction::caDown ].pressed) move( 1);

	if (ctrl->keys[ach::ControlAction::caLeft ].pressed) current->items[index]->left();
	if (ctrl->keys[ach::ControlAction::caRight].pressed) current->items[index]->right();

	if (ctrl->keys[ach::ControlAction::caJump ].pressed) current->items[index]->pick();
	if (ctrl->keys[ach::ControlAction::caMenu ].pressed) current->leave->pick();
}



/***********************************************************************
     * Menu
     * inside

***********************************************************************/
bool ach::Menu::inside(sf::Vector2f v)
{
	return sf::FloatRect(SFML_RECT_ARG(pos.x, line(0), width, current->items.size() * spacing)).contains(v);
}



/***********************************************************************
     * Menu
     * hover

***********************************************************************/
void ach::Menu::hover(sf::Vector2f v)
{
	if (!inside(v))
		return;

	select(floor((v.y - line(0)) / spacing));
}



/***********************************************************************
     * Menu
     * click

***********************************************************************/
void ach::Menu::click(sf::Vector2f v, bool left)
{
	if (!inside(v))
		return;

	hover(v);

	if (left)
		current->items[index]->click();
	else
		current->items[index]->rclick();
}



/***********************************************************************
     * Menu
     * select

***********************************************************************/
void ach::Menu::select(int i)
{
	if (binding && (void*)current->items[i] != (void*)binding && i != (int)current->items.size() - 1)
		return;

	if (index != i)
	{
		index = i;

		sm->play(sfxBlip);
		notify();
	}
}



/***********************************************************************
     * Menu
     * move

***********************************************************************/
void ach::Menu::move(int d)
{
	select(interval_loop(index + d, 0, current->items.size() - 1));
}
