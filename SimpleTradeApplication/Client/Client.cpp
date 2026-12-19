// client.cpp  —  WebSocketClient project
//
// WebSocket client: connects to the server, asks for JSON files by name,
// receives the JSON text, and hands it to your JSON parser (json_parser.cpp).
//
// Based on Boost.Beast's official example "websocket_client_sync.cpp"
// (boost/libs/beast/example/websocket/client/sync). Changes are marked
// with  // >>> CHANGED  comments.
//
// Usage:   client [<host> <port> <file-name> [<file-name> ...]]
// Default: client 127.0.0.1 8080 example_trade.json example_quote.json

#include "json_parser.h"   // >>> CHANGED: your parser

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/connect.hpp>
#include <boost/asio/ip/tcp.hpp>

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

namespace beast = boost::beast;
namespace http = beast::http;
namespace websocket = beast::websocket;
namespace net = boost::asio;
using tcp = boost::asio::ip::tcp;

int main(int argc, char** argv)
{
    try
    {
        // >>> CHANGED: settings have defaults, so you can just press Run.
        std::string host = "127.0.0.1";
        std::string port = "8080";
        std::vector<std::string> files = { "example_trade.json", "example_quote.json" };

        if (argc >= 4)
        {
            host = argv[1];
            port = argv[2];
            files.assign(argv + 3, argv + argc);
        }
        else if (argc != 1)
        {
            std::cerr << "Usage: client [<host> <port> <file-name> [<file-name> ...]]\n"
                << "Example:\n"
                << "    client 127.0.0.1 8080 example_trade.json\n";
            return EXIT_FAILURE;
        }

        // The io_context is required for all I/O
        net::io_context ioc;

        // These objects perform our I/O
        tcp::resolver                  resolver{ ioc };
        websocket::stream<tcp::socket> ws{ ioc };

        // Look up the address (for 127.0.0.1 this is instant)
        auto const results = resolver.resolve(host, port);

        // Make the TCP connection on the IP address we get from a lookup
        auto ep = net::connect(ws.next_layer(), results);

        // The Host header must include the port, e.g. "127.0.0.1:8080"
        host += ':' + std::to_string(ep.port());

        // Set a decorator to change the User-Agent of the handshake
        ws.set_option(websocket::stream_base::decorator(
            [](websocket::request_type& req)
            {
                req.set(http::field::user_agent,
                    std::string(BOOST_BEAST_VERSION_STRING) + " json-ws-client");
            }));

        // Perform the WebSocket handshake
        ws.handshake(host, "/");
        std::cout << "[client] connected to ws://" << host << "\n";

        // >>> CHANGED: request each file and hand the reply to your parser
        for (const std::string& file_name : files)
        {
            // Send the request (just the file name)
            ws.write(net::buffer(file_name));

            // Receive the reply into a buffer
            beast::flat_buffer buffer;
            ws.read(buffer);

            // Turn the buffer into a std::string of JSON text
            std::string json_text = beast::buffers_to_string(buffer.data());
            std::cout << "\n[client] received " << json_text.size()
                << " bytes for " << file_name << "\n";

            // >>> CHANGED: hand the text to YOUR JSON parser
            ParseJson(json_text);
        }

        // Close the WebSocket connection politely
        ws.close(websocket::close_code::normal);
        std::cout << "\n[client] closed\n";
    }
    catch (std::exception const& e)
    {
        std::cerr << "[client] Error: " << e.what() << std::endl;
        std::cerr << "[client] Is the server running?" << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
