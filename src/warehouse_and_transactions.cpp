#include "warehouse_and_transactions.h"

#include <fstream>
#include <iostream>

void WarehouseAndTransactions::readFile(const std::string& filePath,
                                        std::vector<std::vector<std::string>>& data)
{
    std::ifstream in(filePath);

    if (!in.is_open()) return;

    std::string line;

    while (std::getline(in, line)) {
        std::stringstream ss(line);
        std::string part;

        std::vector<std::string> currentRow;

        while (std::getline(ss, part, ';')) {
            currentRow.push_back(part);
        }

        if (!currentRow.empty()) {
            data.push_back(currentRow);
        }
    }

    in.close();
}

void WarehouseAndTransactions::defineData()
{
    std::vector<std::vector<std::string>> data;

    readFile("warehouse.txt", data);

    for (auto& it : data)
    {
        Product product(
            it[1],
            std::stoi(it[2]),
            std::stoi(it[3]),
            std::stoi(it[4])
        );

        _warehouse.insert({ it[0], product });
    }

    data.clear();

    readFile("transactions.txt", data);

    for (auto& it : data)
    {
        TransactionsEntry transaction(
            it[0],
            it[1],
            std::stoi(it[2])
        );

        _transactions.push_back(transaction);
    }
}

void WarehouseAndTransactions::executeTransactions()
{
    for (auto& transactions : _transactions)
    {
        auto it = _warehouse.find(transactions.articul);

        if (it == _warehouse.end())
        {
            std::cout << "Rejected: " << transactions.articul << " doesnt exists\n";
            _report << "Rejected: " << transactions.articul << " doesnt exists\n";
            continue;
        }

        if (transactions.operation == "расход")
        {
            if (_warehouse[transactions.articul].quantity < transactions.quantity)
            {
                std::cout << "Rejected: " << transactions.articul << " rashod " << transactions.quantity << "\n";
                _report << "Rejected: " << transactions.articul << " rashod " << transactions.quantity << "\n";
            }
            else
            {
                _warehouse[transactions.articul].quantity -= transactions.quantity;
            }
        }
        else if (transactions.operation == "приход")
        {
            _warehouse[transactions.articul].quantity += transactions.quantity;
        }
    }
}

void WarehouseAndTransactions::warehouseCost()
{
    int cost = 0;
    for (auto& warehouse : _warehouse)
    {
        cost += warehouse.second.price * warehouse.second.quantity;
    }

    std::cout << "Warehouse cost: " << cost << "\n";
}

void WarehouseAndTransactions::productsBelowMinimum()
{
    std::cout << "Need to buy: ";

    for (auto& warehouse : _warehouse)
    {
        if (warehouse.second.quantity < warehouse.second.minimum)
        {
            std::cout << warehouse.first << " ";
        }
    }
}

void WarehouseAndTransactions::defineNewWarehouseFile()
{
    for (auto& warehouse : _warehouse)
    {
        _newWarehouse << warehouse.first
            << ";" << warehouse.second.name
            << ";" << warehouse.second.quantity
            << ";" << warehouse.second.price
            << ";" << warehouse.second.minimum << "\n";
    }
}

void WarehouseAndTransactions::saveToFile(const std::stringstream& ss, const std::string& filePath)
{
    std::ofstream out(filePath);

    if (out.is_open()) {
        out << ss.str();
        out.close();
    }
}

void WarehouseAndTransactions::start()
{
    defineData();

    for (auto& warehouse : _warehouse)
    {
        std::cout << "Articul: " << warehouse.first
                << " Name: " << warehouse.second.name
                << " Quantity:" << warehouse.second.quantity
                << " Price: " << warehouse.second.price
                << " Minimem: " << warehouse.second.minimum << "\n";
    }

    for (auto& transactions : _transactions)
    {
        std::cout << "Articul: " << transactions.articul
                << " Operation: " << transactions.operation
                << " Quantity:" << transactions.quantity << "\n";
    }

    executeTransactions();
    warehouseCost();
    productsBelowMinimum();
    defineNewWarehouseFile();
    saveToFile(_report, "rejected.txt");
    saveToFile(_newWarehouse, "warehouse_updated.txt");
}
