// json_parser.h  —  WebSocketClient project
//
// The client calls ParseJson() with every message it receives from the server.
// ParseJson() looks at the "T" field and hands the message to the right parser:
//     "t" -> ParseTrade()   (from your JSONparser project)
//     "q" -> ParseQuote()   (from your Examplequoteparser project)
#pragma once
#include <string>

void ParseJson(const std::string& json_text);
