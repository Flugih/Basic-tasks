#ifndef PHONEBOOK_H
#define PHONEBOOK_H

#include <string>
#include <map>

class Phonebook {
private:
    std::map<std::string, std::string> _contactDirectory;

    std::pair<std::string, std::string> extractFirstPart(const std::string& input, char separator);

    void handleAdd(const std::string& arguments);
    void handleDelete(const std::string& arguments);
    void handleFind(const std::string& arguments);
    void handleList();
    void handleSave(const std::string& arguments);
    void handleLoad(const std::string& arguments);
    void handleCount();
    void handleClear();

public:
    void start();
};

#endif // !PHONEBOOK_H