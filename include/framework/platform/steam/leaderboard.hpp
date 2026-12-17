#ifndef __FRAMEWORK_PLATFORM_STEAM_LEADERBOARD
#define __FRAMEWORK_PLATFORM_STEAM_LEADERBOARD


namespace ach
{
	enum LeaderboardCallback
	{
		lbcFindLeaderboard = k_iSteamUserStatsCallbacks + 4,
		lbcDownloadScore   = k_iSteamUserStatsCallbacks + 5,
		lbcUploadScore     = k_iSteamUserStatsCallbacks + 6
	};


	struct LeaderboardSteam : Leaderboard
	{
		SteamLeaderboard_t handle;

		SteamAPICall_t hSteamAPICallFind;
		SteamAPICall_t hSteamAPICallDown;
		SteamAPICall_t hSteamAPICallLoad;
		SteamAPICall_t hSteamAPICallHigh;
		SteamAPICall_t hSteamAPICallBest;


		 LeaderboardSteam(const char *_name, bool _time);
		~LeaderboardSteam();

		void init();
		void update(ISteamUtils *utils);

		bool busy();

		void setHighscore(int score);
		void getHighscore();
		void getBestscore();
		void getLeaderboard(ach::LeaderboardClass lbClass);

		void onFindLeaderboard(LeaderboardFindResult_t       *pResult, bool bIOFailure);
		void onDownloadScore  (LeaderboardScoresDownloaded_t *pResult, bool bIOFailure);
		void onDownloadHigh   (LeaderboardScoresDownloaded_t *pResult, bool bIOFailure);
		void onDownloadBest   (LeaderboardScoresDownloaded_t *pResult, bool bIOFailure);
		void onUploadHiscore  (LeaderboardScoreUploaded_t    *pResult, bool bIOFailure);
	};
}

#endif
