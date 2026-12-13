#ifndef __CONTAINER_CACHE
#define __CONTAINER_CACHE


namespace ach
{
	enum Difficulty
	{
		gdEasy,
		gdNormal,
		gdHard
	};


	enum LevelMode
	{
		lmDream,
		lmReplay,
		lmNavigation,
		lmTraining
	};


	enum LevelState
	{
		lsIntro,
		lsLevel,
		lsOutro
	};


	struct Cache
	{
		ach::DataMap    *current;
		ach::Process    *process;
		ach::Difficulty  difficulty;
		ach::LevelMode   mode;
		ach::LevelState  state;

		sf::Text        *text;

		json_t *campaign;
		json_t *cache;
		json_t *info;

		bool    finished;
		int     cash;
		int     deaths;
		float   playtime;
		float   leveltime;


		 Cache();
		~Cache();

		void update();
		void render();

		void create();
		void style();

		/*  data.cpp  */
		void init();
		void save();
		void clear();
		void reset(ach::Difficulty _difficulty);
		void train(const char *map);
		int  spawn();

		/*  check.cpp  */
		bool isDefault();
		bool isMoneyCollected();
		bool isBeaten(const char *level);
		bool isRevert();
		bool isCutscenes(ach::LevelMode _mode);
		bool isPossible(ach::LevelMode _mode);
		bool isPossibleDream();

		const char* getError(ach::LevelMode _mode);
		const char* getErrorDream();

		/*  state.cpp  */
		void goal();
		void cutscene();
		void revert();
		void finish();
		void warp(const char *map, ach::LevelMode _mode, bool intro);
		void pick(const char *map, ach::LevelMode _mode, bool intro);

		/*  store.cpp  */
		void die();
		void collect(int id, bool money);
		void checkpoint(int id);
		void beat(const char *map);
		void achieve();
		void items(ach::ItemCategory category, ach::Achievement achievement);

		/*  stats.cpp  */
		sf::String getPlaytime();
		sf::String getLeveltime();
		sf::String getCash();
		sf::String getDeaths();
		sf::String getCollected();
		sf::String getItems();
		sf::String getItems(const char *name);

		/*  list.cpp  */
		json_t* listLevels(ach::LevelMode list);
		void    listLevelsDream     (json_t *list);
		void    listLevelsReplay    (json_t *list);
		void    listLevelsNavigation(json_t *list);
		void    listLevelsTraining  (json_t *list);

		/*  flag.cpp  */
		bool getFlag(const char *name);
		void setFlag(const char *name);
		void checkFlag(const char *name);
	};
}

#endif
