#include "phone_book.h"
#include <iostream>
#include <fstream>
#include <windows.h>

using namespace std;

pair<string, string> Phonebook::extractFirstPart(const string& input, char separator)
{
    size_t separatorPos = input.find(separator);
    if (separatorPos == string::npos)
    {
        return make_pair(input, "");
    }
    return make_pair(input.substr(0, separatorPos), input.substr(separatorPos + 1));
}

void Phonebook::handleAdd(const string& arguments)
{
    pair<string, string> contactData = extractFirstPart(arguments, ';');
    string contactName = contactData.first;
    string phoneNumber = contactData.second;

    if (!contactName.empty() && !phoneNumber.empty())
    {
        _contactDirectory[contactName] = phoneNumber;
        cout << "ADD " << contactName << " -> успешно добавлен\n";
    }
    else
    {
        cout << "ADD -> ошибка: имя или номер пустые\n";
    }
}

void Phonebook::handleDelete(const string& arguments) 
{
    if (_contactDirectory.erase(arguments))
    {
        cout << "DELETE " << arguments << " -> контакт удалён\n";
    }
    else
    {
        cout << "DELETE " << arguments << " -> контакт не найден\n";
    }
}

void Phonebook::handleFind(const string& arguments) 
{
    auto found = _contactDirectory.find(arguments);
    if (found != _contactDirectory.end())
    {
        cout << "FIND " << arguments << " -> номер: " << found->second << "\n";
    }
    else
    {
        cout << "FIND " << arguments << " -> контакт не найден\n";
    }
}

void Phonebook::handleList()
{
    if (_contactDirectory.empty())
    {
        cout << "LIST -> справочник пуст\n";
    }
    else
    {
        cout << "--- ТЕЛЕФОННЫЙ СПРАВОЧНИК ---\n";
        for (const auto& item : _contactDirectory)
        {
            cout << "  " << item.first << " : " << item.second << "\n";
        }
        cout << "Всего записей: " << _contactDirectory.size() << "\n";
    }
}

void Phonebook::handleSave(const string& arguments)
{
    ofstream saveFile(arguments);
    if (saveFile.is_open())
    {
        for (const auto& item : _contactDirectory)
        {
            saveFile << item.first << ";" << item.second << "\n";
        }
        saveFile.close();
        cout << "SAVE -> данные сохранены в " << arguments << "\n";
    }
    else
    {
        cout << "SAVE -> ошибка: не удалось создать файл " << arguments << "\n";
    }
}

void Phonebook::handleLoad(const string& arguments)
{
    ifstream loadFile(arguments);
    if (loadFile.is_open())
    {
        string fileLine;
        int loadedCount = 0;
        while (getline(loadFile, fileLine))
        {
            pair<string, string> contactPair = extractFirstPart(fileLine, ';');
            if (!contactPair.first.empty() && !contactPair.second.empty())
            {
                _contactDirectory[contactPair.first] = contactPair.second;
                loadedCount++;
            }
        }
        loadFile.close();
        cout << "LOAD -> загружено " << loadedCount << " контактов из " << arguments << "\n";
    }
    else 
    {
        cout << "LOAD -> ошибка: не удалось открыть файл " << arguments << "\n";
    }
}

void Phonebook::handleCount()
{
    cout << "COUNT -> в справочнике " << _contactDirectory.size() << " контактов\n";
}

void Phonebook::handleClear()
{
    _contactDirectory.clear();
    cout << "CLEAR -> справочник очищен\n";
}

void Phonebook::start()
{
    ifstream commandFile("commands.txt");
    if (!commandFile.is_open())
    {
        cerr << "Ошибка: не удалось открыть файл commands.txt\n";
        return;
    }

    string currentLine;
    while (getline(commandFile, currentLine))
    {
        if (currentLine.empty()) continue;

        pair<string, string> cmdParts = extractFirstPart(currentLine, ';');
        string operation = cmdParts.first;
        string arguments = cmdParts.second;

        if (operation == "ADD") 
        {
            handleAdd(arguments);
        }
        else if (operation == "DELETE")
        {
            handleDelete(arguments);
        }
        else if (operation == "FIND")
        {
            handleFind(arguments);
        }
        else if (operation == "LIST")
        {
            handleList();
        }
        else if (operation == "SAVE")
        {
            handleSave(arguments);
        }
        else if (operation == "LOAD")
        {
            handleLoad(arguments);
        }
        else if (operation == "COUNT")
        {
            handleCount();
        }
        else if (operation == "CLEAR")
        {
            handleClear();
        }
        else {
            cout << "Ошибка: неизвестная команда '" << operation << "'\n";
        }
    }

    commandFile.close();
}