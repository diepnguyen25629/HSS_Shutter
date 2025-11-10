#include <core/engine.h>
#include "position.h"

int main()
{
	// Init Clock, GPIO,...
	System_Init();

	// Init Core Engine
	ENGINE_INIT;

	//Init Components
	Test_Position_Init();

	Engine_Run();
	return 0;
}
