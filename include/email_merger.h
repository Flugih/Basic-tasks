#ifndef EMAIL_MERGER_H
#define EMAIL_MERGER_H

#include <string>
#include <vector>
#include <set>
#include <map>

class EmailMerger {
private:
    std::vector<std::string> _fileList;
    std::set<std::string> _allUniqueEmails;
    std::map<std::string, int> _emailFrequency;

    void processSingleFile(const std::string& fileName);
    void saveAndPrintResults(const std::string& outputFileName);

public:
    EmailMerger(const std::vector<std::string>& files);

    void start();
};

#endif // !EMAIL_MERGER_H