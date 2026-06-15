#include <memory>
#include <windows.h>
#include <vector>
#include <iostream>

#include "logs_analyzer.h"
#include "progress_log.h"
#include "warehouse_and_transactions.h"
#include "encryption_text.h"
#include "phone_book.h"
#include "email_merger.h"

int main(int argc, char* argv[])
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    if (argc < 2) {
        std::cout << "Error: the issue number is not specified!\n";
        return 1; 
    }

    std::unique_ptr<LogsAnalyzer> _LogsAnalyzer = std::make_unique<LogsAnalyzer>();
    std::unique_ptr<ProgressLog> _ProgressLog = std::make_unique<ProgressLog>();
    std::unique_ptr<WarehouseAndTransactions> _WarehouseAndTransactions = std::make_unique<WarehouseAndTransactions>();
    std::unique_ptr<EncryptionText> _EncryptionText = std::make_unique<EncryptionText>(3, "dsf"); // first: caesar shift | second: vigenere key
    std::unique_ptr<Phonebook> _Phonebook = std::make_unique<Phonebook>();

    std::vector<std::string> files{ "group1.txt", "group2.txt", "group3.txt" };
    std::unique_ptr<EmailMerger> _EmailMerger = std::make_unique<EmailMerger>(files);

    switch (std::stoi(argv[1]))
    {
    case 1:
        _LogsAnalyzer->start();
        break;
    case 2:
        _ProgressLog->start();
        break;
    case 3:
        _WarehouseAndTransactions->start();
        break;
    case 4:
        _EncryptionText->start();
        break;
    case 5:
        _Phonebook->start();
        break;
    case 6:
        _EmailMerger->start();
        break;
    default:
        break;
    }
}