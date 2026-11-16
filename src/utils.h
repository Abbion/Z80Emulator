#include <vector>
#include <string>
#include <expected>
#include <filesystem>
#include <string_view>
#include <queue>
#include <source_location>
#include <format>

namespace fs = std::filesystem;

std::string TrimStringWhitespace(std::string_view strv)
{
	auto firstNonWhitespace = strv.find_first_not_of("\t\n\r\v\f");
	if (firstNonWhitespace == std::string_view::npos)
		return {};
	auto lastNonWhitespace = strv.find_last_not_of("\t\n\r\v\f");
	return std::string(strv.substr(firstNonWhitespace, (lastNonWhitespace - firstNonWhitespace) + 1));
}

inline std::vector<std::string> ParseMainArguments(const int argc, char* const argv[])
{
	std::vector<std::string> arguments;
	arguments.reserve(argc);

	for (int i = 0; i < argc; i++)
	{
		std::string arg(argv[i]);
		arguments.push_back(arg);
	}

	return arguments;
}

struct EmulatorSettings {
	fs::path programPath{};
};

std::expected<EmulatorSettings, std::string> CreateEmulatorSettingsFromMainArguments(const std::vector<std::string>& arguments)
{
	EmulatorSettings settings;
	std::queue<std::string> mainArgumentFlags;
	bool firstSkip = false; // We skip the fisrt value because it is the execution path;
	std::source_location location = std::source_location::current();

	for (const auto& argument : arguments)
	{
		if (firstSkip == false)
		{
			firstSkip = true;
			continue;
		}

		auto trimmedArgument = TrimStringWhitespace(argument);
		if (trimmedArgument.empty())
		{
			continue;
		}

		if (trimmedArgument[0] == '-') // Flag
		{
			if (trimmedArgument == "-f")
			{
				mainArgumentFlags.push(trimmedArgument);
			}
			else
			{
				return std::unexpected(std::format("Error: {} - flag [{}] is not supported.", location.function_name(), trimmedArgument));
			}
		}
		else // Flag argument
		{
			if (mainArgumentFlags.empty())
			{
				return std::unexpected(std::format("Error: {} - Argument [{}] passed without a flag.", location.function_name(), trimmedArgument));
			}

			const auto& lastFlag = mainArgumentFlags.back();

			if (lastFlag == "-f")
			{
 				const auto path = fs::path(trimmedArgument);

				if (!fs::exists(path))
				{
					return std::unexpected(std::format("Error: {} - [{}] is not a valid file path.", location.function_name(), trimmedArgument));
				}

				settings.programPath = path;
			}
		}
	}

	if (settings.programPath.empty())
	{
		return std::unexpected(std::format("Error: {} - No execution path provided. Use the -f flag to point a source file.", location.function_name()));
	}

	return settings;
}

