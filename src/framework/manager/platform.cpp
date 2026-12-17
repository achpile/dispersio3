#include "meta/headers.hpp"


/***********************************************************************
     * PlatformManager
     * constructor

***********************************************************************/
ach::PlatformManager::PlatformManager()
{
#ifdef SUPPORT_STEAM
	steam = new ach::Steam();
#endif /* SUPPORT_STEAM */
}



/***********************************************************************
     * PlatformManager
     * destructor

***********************************************************************/
ach::PlatformManager::~PlatformManager()
{
#ifdef SUPPORT_STEAM
	delete steam;
#endif /* SUPPORT_STEAM */
}



/***********************************************************************
     * PlatformManager
     * update

***********************************************************************/
void ach::PlatformManager::update()
{
#ifdef SUPPORT_STEAM
	steam->update();
#endif /* SUPPORT_STEAM */
}



/***********************************************************************
     * PlatformManager
     * init

***********************************************************************/
void ach::PlatformManager::init()
{
#ifdef SUPPORT_STEAM
	steam->init();
#endif /* SUPPORT_STEAM */
}



/***********************************************************************
     * PlatformManager
     * initialized

***********************************************************************/
bool ach::PlatformManager::initialized()
{
#ifdef SUPPORT_STEAM
	return steam->initialized;
#endif /* SUPPORT_STEAM */

	return false;
}



/***********************************************************************
     * PlatformManager
     * language

***********************************************************************/
const char* ach::PlatformManager::language()
{
#ifdef SUPPORT_STEAM
	return steam->language();
#endif /* SUPPORT_STEAM */

	return "english";
}



/***********************************************************************
     * PlatformManager
     * getLeaderboard

***********************************************************************/
ach::Leaderboard* ach::PlatformManager::getLeaderboard(const char *name)
{
#ifdef SUPPORT_STEAM
	return steam->getLeaderboard(name);
#endif /* SUPPORT_STEAM */

	(void)(name);

	return NULL;
}



/***********************************************************************
     * PlatformManager
     * addLeaderboard

***********************************************************************/
void ach::PlatformManager::addLeaderboard(const char *name, bool time)
{
#ifdef SUPPORT_STEAM
	return steam->addLeaderboard(name, time);
#endif /* SUPPORT_STEAM */

	(void)(name);
	(void)(time);
}



/***********************************************************************
     * PlatformManager
     * setHighscore

***********************************************************************/
void ach::PlatformManager::setHighscore(const char *name, unsigned int score)
{
#ifdef SUPPORT_STEAM
	return steam->setHighscore(name, score);
#endif /* SUPPORT_STEAM */

	(void)(name);
	(void)(score);
}



/***********************************************************************
     * PlatformManager
     * setAchievement

***********************************************************************/
void ach::PlatformManager::setAchievement(const char *name)
{
#ifdef SUPPORT_STEAM
	steam->setAchievement(name);
#endif /* SUPPORT_STEAM */

	(void)(name);
}



/***********************************************************************
     * PlatformManager
     * getAchievement

***********************************************************************/
bool ach::PlatformManager::getAchievement(const char *name)
{
#ifdef SUPPORT_STEAM
	return steam->getAchievement(name);
#endif /* SUPPORT_STEAM */

	(void)(name);

	return false;
}
