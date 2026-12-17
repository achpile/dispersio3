#ifndef __FRAMEWORK_PLATFORM_ENTRY
#define __FRAMEWORK_PLATFORM_ENTRY


namespace ach
{
	struct LeaderboardEntry
	{
		sf::String    id;
		sf::String    value;

		std::string   name;

		unsigned long rank;
		unsigned int  score;
		bool          own;


		 LeaderboardEntry(unsigned long _rank, unsigned int _score, bool time, std::string _name, bool _own);
		~LeaderboardEntry();
	};
}

#endif
