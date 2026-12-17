#include "meta/headers.hpp"


/***********************************************************************
     * Leaderboard
     * constructor

***********************************************************************/
ach::Leaderboard::Leaderboard(const char *_name, bool _time)
{
	strncpy(name, _name, STR_LEN_NAME);

	status      = ach::LeaderboardStatus::lsFailed;
	initialized = false;
	synced      = false;
	time        = _time;
	high        = 0;
	best        = 0;
	rank        = 0;
}



/***********************************************************************
     * Leaderboard
     * destructor

***********************************************************************/
ach::Leaderboard::~Leaderboard()
{
}
