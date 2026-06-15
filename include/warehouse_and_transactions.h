#ifndef WAREHOUSEANDTRANSACTIONS_H
#define WAREHOUSEANDTRANSACTIONS_H

#include <string>
#include <vector>
#include <map>
#include <sstream>

struct Product
{
	std::string name;
	int quantity;
	int price;
	int minimum;
};

struct TransactionsEntry
{
	std::string articul;
	std::string operation;
	int quantity;
};

class WarehouseAndTransactions
{
private:
	std::map<std::string, Product> _warehouse;
	std::vector<TransactionsEntry> _transactions;

	std::stringstream _report;
	std::stringstream _newWarehouse;

	void readFile(const std::string& filePath, std::vector<std::vector<std::string>>& data);
	void defineData();

	void executeTransactions();
	void warehouseCost();
	void productsBelowMinimum();
	void defineNewWarehouseFile();

	void saveToFile(const std::stringstream& ss, const std::string& filePath);
public:
	void start();
};


#endif // !WAREHOUSEANDTRANSACTIONS_H