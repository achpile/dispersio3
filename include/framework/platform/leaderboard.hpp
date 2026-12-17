#ifndef __FRAMEWORK_PLATFORM_LEADERBOARD
#define __FRAMEWORK_PLATFORM_LEADERBOARD


namespace ach
{
	enum LeaderboardStatus
	{
		lsLoading,
		lsSuccess,
		lsFailed,
		lsNoData
	};


	enum LeaderboardClass
	{
		lcNearest,
		lcFriends,
		lcBest,
	};


	struct Leaderboard
	{
		std::vector<ach::LeaderboardEntry> entries;
		ach::LeaderboardStatus             status;

		int   high;
		int   best;
		int   rank;

		char  name[STR_LEN_NAME];
		bool  initialized;
		bool  synced;
		bool  time;


		         Leaderboard(const char *_name, bool _time);
		virtual ~Leaderboard();

		virtual bool busy()            { return false; };

		virtual void setHighscore(int) {};
		virtual void getHighscore()    {};
		virtual void getBestscore()    {};
		virtual void getLeaderboard(ach::LeaderboardClass) {};
	};
}

#endif
