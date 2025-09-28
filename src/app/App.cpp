#include "process/Process.h"

int main()
{
	if (!omni::Process::get_instance()->initialize()) {
		return -1;
	}

	omni::Process::get_instance()->run();

	return 0;
}