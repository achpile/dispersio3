#ifndef __STATE_GAME
#define __STATE_GAME


namespace ach
{
	struct StateGame : StateBase
	{
		ach::Process *proc;

		 StateGame();
		~StateGame();

		void update();
		void event(SFML_EVENT_DECL e);

		void translate();
		void style();

		void create();
		void finish();
	};
}

#endif
