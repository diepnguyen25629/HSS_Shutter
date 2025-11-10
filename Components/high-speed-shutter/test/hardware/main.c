#include "hardware.h"

int main()
{
	// Init Clock, GPIO,...
	System_Init();

	// Init Core Engine
	ENGINE_INIT;

	//Init Components
	Test_Hardware_Init();

	Engine_Run();
	return 0;
}
