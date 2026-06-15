#include "logs_analyzer.h"

#include <fstream>
#include <vector>
#include <iostream>

void LogsAnalyzer::readFile(const std::string& filePath)
{
	std::ifstream in(filePath);

	std::string ip, method, URL, date, time_duration;
	int code;

	if (!in.is_open()) return;

	while (in >> 
			date >> 
			time_duration >> 
			ip >> 
			method >> 
			URL >> 
			code)
	{
		std::stringstream ss;

		std::chrono::year_month_day ymd;
		std::chrono::seconds ct;

		ss << date;
		ss >> std::chrono::parse("%F", ymd);
		
		ss.clear();
		ss.str("");

		ss << time_duration;
		ss >> std::chrono::parse(R"(%H:%M:%S)", ct);

		LogEntry log = { 
			ymd,
			ct,
			ip, 
			method, 
			URL, 
			code 
		};

		_logs.push_back(log);
	}

	in.close();
}

std::pair<std::string, int> LogsAnalyzer::maxCount(std::map<std::string, int>& container)
{
	auto it = std::max_element(container.begin(), container.end(),
		[](const auto& p1, const auto& p2) {
			return p1.second < p2.second;
		});

	return { it->first, it->second };
}

void LogsAnalyzer::countFrequencies(const std::string& value, 
									std::map<std::string, int>& container)
{
	auto it = container.find(value);

	// dont find
	if (it == container.end())
	{
		container.insert({ value, 1 });
	}
	// oh yeah find
	else
	{
		it->second += 1;
	}
}

void LogsAnalyzer::printTotalCount()
{
	std::cout << "Total requests counts: " << _logs.size() << "\n";
}

void LogsAnalyzer::printCodesStats()
{
	int successfulCodes = 0;
	int otherCodes = 0;

	for (auto& log : _logs)
	{
		if (log.code == 200)
		{
			successfulCodes++;
		}
		else
		{
			otherCodes++;
		}
	}

	std::cout << "Successful codes: " << successfulCodes << "\t" 
				<< "Error codes: " << otherCodes << "\n";
}

void LogsAnalyzer::printUniqueIP()
{
	std::map<std::string, int> uniqueIP;

	for (auto& log : _logs)
	{
		countFrequencies(log.ip, uniqueIP);
	}

	if (uniqueIP.empty()) return;

	for (auto& [ip, count] : uniqueIP)
	{
		std::cout << "IP: " << ip << " -> " << count << " requests\n";
 	}
}

void LogsAnalyzer::printMostRequestesURL()
{
	std::map<std::string, int> requestCount;

	for (auto& log : _logs)
	{
		countFrequencies(log.URL, requestCount);
	}

	if (requestCount.empty()) return;

	std::pair<std::string, int> mostUsedMethod = maxCount(requestCount);

	std::cout << "Most used method: " << mostUsedMethod.first << "\n";
}

void LogsAnalyzer::printMostUploadedTime()
{
	std::map<std::string, int> timesCount;

	for (auto& log : _logs)
	{
		std::chrono::hh_mm_ss time{ log.time_duration };
		countFrequencies(std::format("{:%H}", time), timesCount);
	}

	if (timesCount.empty()) return;

	std::pair<std::string, int> mostUploadedTime = maxCount(timesCount);

	std::cout << "Most uploaded time: " << mostUploadedTime.first << "\n";
}

void LogsAnalyzer::saveToFile(int code, const std::string& filePath)
{
	std::ofstream out(filePath);

	for (auto& log : _logs)
	{
		if (log.code == code && out.is_open())
		{
			std::chrono::hh_mm_ss time{ log.time_duration };

			out << log.date << " "
				<< std::format("{:%H:%M:%S}", time) << " "
				<< log.ip << " "
				<< log.method << " "
				<< log.URL << " "
				<< log.code << "\n";
		}
	}

	out.close();
}

void LogsAnalyzer::start()
{
	readFile("server.log");

	for (auto& log : _logs)
	{
		std::chrono::hh_mm_ss time{ log.time_duration };

		std::cout << log.date << " "
					<< std::format("{:%H:%M:%S}", time) << " "
					<< log.ip << " "
					<< log.method << " "
					<< log.URL << " "
					<< log.code << "\n\n";
	}

	printTotalCount();
	printCodesStats();
	printUniqueIP();
	printMostRequestesURL();
	printMostUploadedTime();
	saveToFile(404, "errors_404.txt");
}
