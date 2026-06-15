#ifndef PROGRESSLOG_H
#define PROGRESSLOG_H

#include <string>
#include <vector>
#include <sstream>
#include <map>

struct StudentEntry 
{
	std::string name;
	std::string subject;
	uint16_t grade;
};

class ProgressLog
{
private:
	std::vector<StudentEntry> _students;
	std::stringstream _report;

	void readFile(const std::string& filePath);

	void colculateStats(uint16_t grade,
						const std::string& value, 
						std::map<std::string, std::pair<int, int>>& container);
	void printAndSave(const std::string& str);
	std::map<std::string, double> calculateStudentAverageGrade();
	std::pair<std::string, double> maxAverage(std::map<std::string, double>& container);

	// Print
	void printEachAverageGrade();
	void printEachObjectAverageGrade();
	void printExcelentAndNotExcellentStudents();
	void printAverageGradeRating();

	void saveToFile(const std::string& filePath);

public:
	void start();
};

#endif // !PROGRESSLOG_H