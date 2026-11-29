// test.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <yaml.h>

#include <iostream>
#include <filesystem>

int wmain(int argc, wchar_t* argv[])
{
	constexpr const wchar_t* testFileName = L"test.yaml";
	std::filesystem::path selfExe{ argv[0] };
	std::filesystem::path testFile;
	for (std::filesystem::path dir = selfExe.parent_path(); !dir.empty(); dir = dir.parent_path())
	{
		testFile = dir / testFileName;
		if (std::filesystem::is_regular_file(testFile))
		{
			break;
		}
		testFile.clear();
	}

	if (testFile.empty())
	{
		std::wcerr << L"Test file not found" << std::endl;
		return 1;
	}

	std::unique_ptr<FILE, decltype(&fclose)> file{ nullptr, & fclose };
	{
		FILE* rawFile;
		errno_t openErr = _wfopen_s(&rawFile, testFile.wstring().c_str(), L"r");
		if (openErr == 0)
		{
			file = std::move(std::unique_ptr<FILE, decltype(&fclose)>{ rawFile, & fclose });
		}
	}
	if (!file) {
		std::wcerr << L"file not found\n\t" << testFile << std::endl;
		return 2;
	}

	std::unique_ptr<yaml_parser_t, decltype(&yaml_parser_delete)> parser{ nullptr, & yaml_parser_delete };
	yaml_parser_t parserMem;
	{
		if (yaml_parser_initialize(&parserMem) != 0)
		{
			parser = std::move(std::unique_ptr<yaml_parser_t, decltype(&yaml_parser_delete)>{ &parserMem, & yaml_parser_delete });
		}
	}
	if (!parser)
	{
		std::wcerr << L"Failed to yaml_parser_initialize" << std::endl;
		return 3;
	}

	yaml_parser_set_input_file(parser.get(), file.get());

	size_t pos = 0;
	constexpr const yaml_event_type_t expected_events[] = {
		YAML_STREAM_START_EVENT,
		YAML_DOCUMENT_START_EVENT,
		YAML_MAPPING_START_EVENT,
		YAML_SCALAR_EVENT,
		YAML_SCALAR_EVENT,
		YAML_SCALAR_EVENT,
		YAML_SEQUENCE_START_EVENT,
		YAML_SCALAR_EVENT,
		YAML_SCALAR_EVENT,
		YAML_SEQUENCE_END_EVENT,
		YAML_MAPPING_END_EVENT,
		YAML_DOCUMENT_END_EVENT,
		YAML_STREAM_END_EVENT,
		YAML_NO_EVENT
	};

	yaml_event_t event{ .type = YAML_NO_EVENT };
	while (event.type != YAML_STREAM_END_EVENT)
	{
		if (!yaml_parser_parse(parser.get(), &event))
		{
			std::wcerr << L"Failed to parse yaml: " << parser->error
				<< L" @(" << parser->problem_mark.line
				<< L"," << parser->problem_mark.column
				<< L")" << std::endl;
			return 4;
		}

		if (event.type == YAML_NO_EVENT) continue;

		if (event.type == expected_events[pos])
		{
			pos++;
		}
		else
		{
			std::wcerr << L"Expected event " << pos << L" = " << expected_events[pos] << L"; got " << event.type
				<< L" @(" << parser->mark.line
				<< L"," << parser->mark.column
				<< L")" << std::endl;
			return 5;
		}
	}

	std::wcout << L"Test file parsed as expected\n";

	return 0;
}
