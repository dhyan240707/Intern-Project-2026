// json_parser.cpp  —  WebSocketClient project
//
// Your JSON parsing code from GitHub (dhyan240707/Intern-Project-2026), adapted
// so the client can call it:
//
//   ParseTrade()  <- JSONparser/JSONparser.cpp
//   ParseQuote()  <- Examplequoteparser/Examplequoteparser.cpp
//
// What changed from the originals:
//   * Each original program had its own main() and read a .json FILE.
//     Here each one is a normal function that receives the already-parsed
//     JSON that arrived over the WebSocket, so no file is opened.
//   * The field-reading lines (data.at("...").get<...>()) are the same as yours.
//   * Added "\n" to the trade output so each field prints on its own line.

#include "json_parser.h"

#include <iostream>
#include <string>
#include <nlohmann/json.hpp>
using namespace std;

using json = nlohmann::json;

// ---- From JSONparser.cpp (trade message, "T": "t") --------------------------
static void ParseTrade(const json& data)
{
	std::string messagetype = data.at("T").get<std::string>();
	long long tradeid = data.at("i").get<long long>();
	std::string symbol = data.at("S").get<std::string>();
	std::string exchange = data.at("x").get<std::string>();
	double price = data.at("p").get<double>();
	long long size = data.at("s").get<long long>();
	std::string timestamp = data.at("t").get<std::string>();
	std::string tape = data.at("z").get<std::string>();

	cout << "Message Type:" << messagetype << "\n";
	cout << "Trade ID:" << tradeid << "\n";
	cout << "Symbol:" << symbol << "\n";
	cout << "Exchange:" << exchange << "\n";
	cout << "Price:" << price << "\n";
	cout << "Size:" << size << "\n";
	cout << "Timestamp:" << timestamp << "\n";
	cout << "Tape:" << tape << "\n";
	cout << "Conditions:";
	json conditions = data.at("c");

	for (size_t i = 0; i < conditions.size(); i++)
	{
		cout << conditions.at(i).get<std::string>() << " ";
	}
	cout << "\n";
}

// ---- From Examplequoteparser.cpp (quote message, "T": "q") ------------------
static void ParseQuote(const json& data)
{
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
	for (size_t i = 0; i < conditions.size(); i++)
	{
		cout << conditions.at(i).get<std::string>() << " ";
	}
	cout << "\n";
}

// ---- Entry point the client calls -------------------------------------------
void ParseJson(const std::string& json_text)
{
	try
	{
		json data = json::parse(json_text);   // text -> JSON object

		if (data.contains("error"))           // the server sent an error message
		{
			cout << "Server error: " << data.at("error").get<std::string>() << "\n";
			return;
		}

		std::string type = data.at("T").get<std::string>();
		if (type == "t")
			ParseTrade(data);
		else if (type == "q")
			ParseQuote(data);
		else
			cout << "Unknown message type '" << type << "':\n" << data.dump(2) << "\n";
	}
	catch (const json::exception& e)
	{
		// Bad JSON or a missing field: report it instead of crashing
		cout << "Could not parse message: " << e.what() << "\n";
	}
}
