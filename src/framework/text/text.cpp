#include "meta/headers.hpp"


/***********************************************************************
     * Text
     * constructor

***********************************************************************/
ach::Text::Text(ach::TextStyle *theme)
{
	align   = ach::TextAlign::taLeft;
	layer   = ach::RenderLayer::rlGUI;
	text    = new sf::Text(SFML_TEXT_ARG(*theme->font));
	pos     = sf::Vector2f(0.0f, 0.0f);
	width   = 0.0f;
	string  = "";

	style(theme);
}



/***********************************************************************
     * Text
     * destructor

***********************************************************************/
ach::Text::~Text()
{
	delete text;

	strings.clear();
}



/***********************************************************************
     * Text
     * render

***********************************************************************/
void ach::Text::render()
{
	list_foreach(strings)
		print(i, color);
}



/***********************************************************************
     * Text
     * style

***********************************************************************/
void ach::Text::style(ach::TextStyle *theme)
{
	setFont(theme->font);
	setColor(theme->color);
	setSize(theme->size);
	setSpacing(theme->spacing());
}



/***********************************************************************
     * Text
     * setString

***********************************************************************/
void ach::Text::setString(sf::String _string)
{
	string = _string;

	calc();
}



/***********************************************************************
     * Text
     * setPosition

***********************************************************************/
void ach::Text::setPosition(sf::Vector2f _pos)
{
	pos = _pos;
}



/***********************************************************************
     * Text
     * setWidth

***********************************************************************/
void ach::Text::setWidth(float _width)
{
	width = _width;

	calc();
}



/***********************************************************************
     * Text
     * setFont

***********************************************************************/
void ach::Text::setFont(sf::Font *font)
{
	text->setFont(*font);

	calc();
}



/***********************************************************************
     * Text
     * setSize

***********************************************************************/
void ach::Text::setSize(int size)
{
	text->setCharacterSize(size);

	calc();
}



/***********************************************************************
     * Text
     * setColor

***********************************************************************/
void ach::Text::setColor(sf::Color _color)
{
	color = _color;
}



/***********************************************************************
     * Text
     * setSpacing

***********************************************************************/
void ach::Text::setSpacing(int _spacing)
{
	spacing = _spacing + MENU_SPACING;
}



/***********************************************************************
     * Text
     * setAlign

***********************************************************************/
void ach::Text::setAlign(ach::TextAlign _align)
{
	align = _align;
}



/***********************************************************************
     * Text
     * setLayer

***********************************************************************/
void ach::Text::setLayer(ach::RenderLayer _layer)
{
	layer = _layer;
}



/***********************************************************************
     * Text
     * print

***********************************************************************/
void ach::Text::print(int index, sf::Color _color)
{
	text->setFillColor(_color);

	text_draw(text, strings[index], pos.x, top(index), width, align, layer);
}



/***********************************************************************
     * Text
     * height

***********************************************************************/
float ach::Text::height()
{
	return spacing * strings.size();
}



/***********************************************************************
     * Text
     * top

***********************************************************************/
float ach::Text::top(int index)
{
	return pos.y + spacing * index;
}



/***********************************************************************
     * Text
     * calc

***********************************************************************/
void ach::Text::calc()
{
	strings.clear();
	words.clear();

	if (!string.getSize())
		return;

	split();

	if (!words.size())
		return;

	merge();
}



/***********************************************************************
     * Text
     * split

***********************************************************************/
void ach::Text::split()
{
	size_t cur = 0;
	size_t pos = 0;

	while (cur < string.getSize())
	{
		pos = string.find(" ", cur);

		words.push_back(string.substring(cur, pos - cur));

		if (pos == sf::String::InvalidPos)
			break;

		cur = pos + 1;
	}
}



/***********************************************************************
     * Text
     * merge

***********************************************************************/
void ach::Text::merge()
{
	sf::String str = words[0];

	for (size_t i = 1; i < words.size(); i++)
	{
		if (words[i] == STR_NEWLINE)
		{
			strings.push_back(str);
			strings.push_back("");
			str = "";

			continue;
		}

		text->setString(str + " " + words[i]);

		if (SFML_RECT_WIDTH(text->getLocalBounds()) > width)
		{
			strings.push_back(str);
			str = "";
		}

		if (!str.isEmpty())
			str += " ";

		str += words[i];
	}

	strings.push_back(str);
}
