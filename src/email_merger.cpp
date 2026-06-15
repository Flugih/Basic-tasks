#include "email_merger.h"
#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

EmailMerger::EmailMerger(const vector<string>& files) : _fileList(files) 
{}

void EmailMerger::processSingleFile(const string& fileName)
{
    ifstream inputFile(fileName);
    if (!inputFile.is_open())
    {
        return;
    }

    string emailAddress;
    set<string> emailsInThisFile; 

    while (inputFile >> emailAddress)
    {
        if (emailAddress.empty())
        {
            continue;
        }
        _allUniqueEmails.insert(emailAddress);
        emailsInThisFile.insert(emailAddress);
    }
    inputFile.close();

    for (const auto& email : emailsInThisFile)
    {
        _emailFrequency[email]++;
    }
}

void EmailMerger::saveAndPrintResults(const string& outputFileName)
{
    ofstream outputFile(outputFileName);
    if (!outputFile.is_open())
    {
        cerr << "Ошибка: не удалось создать " << outputFileName << "\n";
        return;
    }

    cout << "--- ВСЕ УНИКАЛЬНЫЕ EMAIL ---\n";
    outputFile << "--- ВСЕ УНИКАЛЬНЫЕ EMAIL ---\n";

    for (const auto& email : _allUniqueEmails)
    {
        cout << email << "\n";
        outputFile << email << "\n";
    }

    cout << "\n--- EMAIL В НЕСКОЛЬКИХ ФАЙЛАХ ---\n";
    outputFile << "\n--- EMAIL В НЕСКОЛЬКИХ ФАЙЛАХ ---\n";

    for (const auto& item : _emailFrequency)
    {
        if (item.second > 1)
        {
            cout << item.first << " (встречается в " << item.second << " файлах)\n";
            outputFile << item.first << " (встречается в " << item.second << " файлах)\n";
        }
    }

    outputFile.close();
    cout << "\nОбработка завершена. Результат сохранён в " << outputFileName << "\n";
}

void EmailMerger::start()
{
    for (const auto& fileName : _fileList)
    {
        processSingleFile(fileName);
    }

    saveAndPrintResults("merged.txt");
}