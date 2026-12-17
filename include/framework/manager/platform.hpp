#ifndef __FRAMEWORK_MANAGER_PLATFORM
#define __FRAMEWORK_MANAGER_PLATFORM


namespace ach
{
	struct PlatformManager
	{
#ifdef SUPPORT_STEAM
		ach::Steam *steam;
#endif /* SUPPORT_STEAM */


		 PlatformManager();
		~PlatformManager();

		void update();
		void init();
		bool initialized();

		const char       *language();
		ach::Leaderboard *getLeaderboard(const char *name);
		void              addLeaderboard(const char *name, bool time);

		void setHighscore  (const char *name, unsigned int score);
		void setAchievement(const char *name);
		bool getAchievement(const char *name);
	};
}

#endif
