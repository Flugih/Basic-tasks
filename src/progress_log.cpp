#include "progress_log.h"

#include <fstream>
#include <iostream>
#include <iomanip>
#include <algorithm>

void ProgressLog::readFile(const std::string& filePath)
{
	std::ifstream in(filePath);

	if (!in.is_open()) return;

	std::string line;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string part;

        std::string name, objest, grade;

        std::getline(ss, name, ';');
        std::getline(ss, objest, ';');
        std::getline(ss, grade);

        StudentEntry student = { 
            name, 
            objest, 
            std::stoul(grade, nullptr) 
        };

        _students.push_back(student);
    }

    in.close();
}

void ProgressLog::colculateStats(uint16_t grade, 
                                const std::string& value,
                                std::map<std::string, std::pair<int, int>>& container)
{
    auto it = container.find(value);

    // dont find
    if (it == container.end())
    {
        container.insert({ value, {grade, 1} });
    }
    // oh yeah find
    else
    {
        it->second.first += grade;
        it->second.second += 1;
    }
}

void ProgressLog::printAndSave(const std::string& str)
{
    std::cout << str;
    _report << str;
}

std::map<std::string, double> ProgressLog::calculateStudentAverageGrade()
{
    std::map<std::string, std::pair<int, int>> studentsStat;

    for (auto& student : _students)
    {
        colculateStats(student.grade, student.name, studentsStat);
    }

    std::map<std::string, double> studentsAverage;

    for (auto& student : studentsStat)
    {
        double average = (double)student.second.first / student.second.second;
        studentsAverage.insert({ student.first, average });
    }

    return studentsAverage;
}

std::pair<std::string, double> ProgressLog::maxAverage(std::map<std::string, double>& container)
{
    auto it = std::max_element(container.begin(), container.end(),
        [](const auto& p1, const auto& p2) {
            return p1.second < p2.second;
        });

    return { it->first, it->second };
}

void ProgressLog::printEachAverageGrade()
{
    std::map<std::string, double> studentsStat = calculateStudentAverageGrade();
    std::stringstream ss;

    for (auto& student : studentsStat)
    {
        std::string verbalGrade = [=] () -> std::string {
            if (student.second > 4.5 && student.second <= 5) return " (отлично)";
            else if (student.second > 3.5 && student.second < 4.49) return " (хорошо)";
            else if (student.second > 2.5 && student.second < 3.49) return " (удовлетворительно)";
			else if (student.second < 2.5) return " (плохо)";
            }();

        ss << "Student: " << student.first
            << " Average grade: " << std::fixed << std::setprecision(2) << student.second <<
            verbalGrade << "\n";
        printAndSave(ss.str());

        ss.clear();
        ss.str("");
    }
}

void ProgressLog::printEachObjectAverageGrade()
{
    std::map<std::string, std::pair<int, int>> subjectStat;
    std::stringstream ss;

    for (auto& student : _students)
    {
        colculateStats(student.grade, student.subject, subjectStat);
    }

    std::map<std::string, double> subjectsAverage;

    for (auto& subject : subjectStat)
    {
        double average = (double)subject.second.first / subject.second.second;
        subjectsAverage.insert({ subject.first, average });
    }

    for (auto& subject : subjectsAverage)
    {
        ss << "Subject: " << subject.first
            << " Average grade: " << std::fixed << std::setprecision(2) << subject.second << "\n";
        printAndSave(ss.str());

        ss.clear();
        ss.str("");
    }
}

void ProgressLog::printExcelentAndNotExcellentStudents()
{
    std::map<std::string, double> studentsStat = calculateStudentAverageGrade();

    for (auto& student : studentsStat)
    {
        if (student.second == 5.0)
        {
            std::string str = "Student: " + student.first + " is excellent student, all 5\n";;
            printAndSave(str);
        }
    }

    for (auto& student : _students)
    {
        if (student.grade == 2)
        {
            std::string str = "Student: " + student.name + " is a bad student, have 2\n";;
            printAndSave(str);
        }
    }
}

void ProgressLog::printAverageGradeRating()
{
    std::map<std::string, double> studentsStat = calculateStudentAverageGrade();
    std::vector<std::pair<std::string, double>> sortedStudents(studentsStat.begin(), studentsStat.end());

    std::sort(sortedStudents.begin(), sortedStudents.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        });

    for (const auto& student : sortedStudents)
    {
        std::cout << "Student: " << student.first
            << " Average grade: " << std::fixed << std::setprecision(2) << student.second << "\n";

        _report << "Student: " << student.first
            << " Average grade: " << std::fixed << std::setprecision(2) << student.second << "\n";
    }
}

void ProgressLog::saveToFile(const std::string& filePath)
{
    std::ofstream out(filePath);

    if (out.is_open()) {
        out << _report.str();
        out.close();
    }
}

void ProgressLog::start()
{
    readFile("students.txt");

    for (auto& student : _students)
    {
        std::cout << "Name: " << student.name
                << " Object: " << student.subject
                << " Grade: " << student.grade << "\n";
    }

    _report << "--- EachAverageGrade ---\n";
    printEachAverageGrade();

    _report << "\n--- EachObjectAverageGrade ---\n";
    printEachObjectAverageGrade();

    _report << "\n--- ExcelentAndNotExcellentStudents ---\n";
    printExcelentAndNotExcellentStudents();

    _report << "\n--- AverageGradeRating ---\n";
    printAverageGradeRating();

    saveToFile("report.txt");
}
