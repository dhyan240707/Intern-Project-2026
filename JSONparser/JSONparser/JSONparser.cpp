#include <iostream>
#include <string>
#include <fstream>
#include <nlohmann/json.hpp>
using namespace std;

using json = nlohmann::json;

int main()
{
	std::ifstream file("example_trade.json");

	if (!file.is_open())
	{
		cout << "Could not open the JSON file";
	}

	json data = json::parse(file);

	std::string messagetype = data.at("T").get<std::string>();
	long long tradeid = data.at("i").get<long long>();
	std::string symbol = data.at("S").get<std::string>();
	std::string exchange = data.at("x").get<std::string>();
	double price = data.at("p").get<double>();
	long long size = data.at("s").get<long long>();
	std::string timestamp = data.at("t").get<std::string>();
	std::string tape = data.at("z").get<std::string>();

	cout << "Message Type:" << messagetype;
	cout << "Trade ID:" << tradeid;
	cout << "Symbol:" << symbol;
	cout << "Exchange:" << exchange;
	cout << "Price:" << price;
	cout << "Size:" << size;
	cout << "Timestamp:" << timestamp;
	cout << "Tape:" << tape;
	cout << "Conditions:";
	json conditions = data.at("c");

	for (size_t i = 0; i < conditions.size(); i++)
	{
		cout << conditions.at(i).get<std::string>();
	}
}