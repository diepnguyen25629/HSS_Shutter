#include <core/engine.h>
#include "voltage.h"

int main()
{
	// Init Clock, GPIO,...
	System_Init();

	// Init Core Engine
	ENGINE_INIT;

	//Init Components
	Test_Voltage_Init();

	Engine_Run();
	return 0;
}
