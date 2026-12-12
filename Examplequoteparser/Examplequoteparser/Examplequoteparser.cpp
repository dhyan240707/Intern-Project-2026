#include<iostream>
#include<fstream>
#include<string>
#include<nlohmann/json.hpp>
using namespace std;

using json = nlohmann::json;

int main()
{
	std::ifstream file("example_quote.json");

	if (!file.is_open())
	{
		cout << "File not able to be opened";
	}

	json data = json::parse(file);

	std::string messagetype = data.at("T").get<std::string>();
	std::string symbol = data.at("S").get<std::string>();
	std::string bidexchange = data.at("bx").get<std::string>();
	double bidprice = data.at("bp").get<double>();
	long long bidsize = data.at("bs").get<long long>();
	std::string askexchange = data.at("ax").get<std::string>();
	double askprice = data.at("ap").get<double>();
	long long asksize = data.at("as").get<long long>();
	std::string timestamp = data.at("t").get<std::string>();
	std::string tape = data.at("z").get<std::string>();

	cout << "Message type:" << messagetype << "\n";
	cout << "Symbol:" << symbol << "\n";
	cout << "Bid          : " << bidprice << " x " << bidsize << " (exchange " << bidexchange << ")\n";
	cout << "Ask          : " << askprice << " x " << asksize << " (exchange " << askexchange << ")\n";
	cout << "Spread       : " << askprice - bidprice << "\n";
	cout << "Time stamp:" << timestamp << "\n";
	cout << "Tape:" << tape << "\n";

	cout << "Conditions:";
	json conditions = data.at("c");
	for (int i = 0; i < conditions.size();i++)
	{
		cout << conditions.at(i).get<std::string>();
	}
}