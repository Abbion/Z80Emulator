#include "program_reader.h"
#include "utils.h"

int main(int argc, char *argv[])
{
	const auto emulatorArguments = ParseMainArguments(argc, argv);
	const auto emulatorSettings = CreateEmulatorSettingsFromMainArguments(emulatorArguments);

 	if (!emulatorSettings.has_value())
	{
		std::println("{}", emulatorSettings.error());
		return -1;
	}

	std::println("Success");
	
    return 0;
}
