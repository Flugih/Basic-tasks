#ifndef LOGSANALYZER_H
#define LOGSANALYZER_H

#include <string>
#include <chrono>
#include <map>

struct LogEntry
{
	std::chrono::year_month_day date;
	std::chrono::seconds time_duration;
	std::string ip;
	std::string method;
	std::string URL;
	int code;
};

class LogsAnalyzer
{
private:
	std::vector<LogEntry> _logs;

	void readFile(const std::string& filePath);

	std::pair<std::string, int> maxCount(std::map<std::string, int>& container);

	void countFrequencies(const std::string& value,
						std::map<std::string, int>& container);
	
	// Prints
	void printTotalCount();
	void printCodesStats();
	void printUniqueIP();
	void printMostRequestesURL();
	void printMostUploadedTime();

	// fstream
	void saveToFile(int code, const std::string& filePath);

public:
	void start();
};

#endif // !LOGSANALYZER_H
