#include "meta/headers.hpp"


/***********************************************************************
     * LeaderboardEntry
     * constructor

***********************************************************************/
ach::LeaderboardEntry::LeaderboardEntry(unsigned long _rank, unsigned int _score, bool time, std::string _name, bool _own)
{
	rank  = _rank;
	score = _score;
	name  = _name;
	own   = _own;

	id    = std::to_string(rank) + ". " + str_utf8(name);
	value = (time) ? str_time(((float)score) / 1000.0f) : sf::String(std::to_string(score));
}



/***********************************************************************
     * LeaderboardEntry
     * destructor

***********************************************************************/
ach::LeaderboardEntry::~LeaderboardEntry()
{
}
