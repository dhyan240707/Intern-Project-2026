#include<iostream>
#include<fstream>
#include<string>
#include<nlohmann/json.hpp>
using namespace std;

using json = nlohmann::ordered_json;

int main()
{
	ifstream infile("example_quote.json");

	if (!infile.is_open())
	{
		cout << "Could not open the file";
	}

	json data = json::parse(infile);
	infile.close();

	cout << "BEFORE:\n" << data.dump(2) << "\n\n";

	data["bp"] = 88.10;
	data["ap"] = 88.15;
	data["as"] = 10;

	double spread = data.at("ap").get<double>() - data.at("bp").get<double>();
	data["spread"] = spread;

	data["c"].push_back("N");
	data.erase("z");

	cout << "AFTER:\n" << data.dump(2) << "\n\n";

	ofstream outfile("example_quote_modified.json");

	if (!outfile.is_open())
	{
		cout << "Could not create the file:";
	}

	outfile << data.dump(2);
	outfile.close();
}