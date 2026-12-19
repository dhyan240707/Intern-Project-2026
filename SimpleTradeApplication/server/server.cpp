// server.cpp  —  WebSocketServer project
//
// WebSocket server that reads a JSON file from disk and sends its text to the client.
//
// Based on Boost.Beast's official example "websocket_server_sync.cpp"
// (boost/libs/beast/example/websocket/server/sync). Changes from the
// original example are marked with  // >>> CHANGED  comments.
//
// Original example: echoes back whatever the client sends.
// This version:     client sends a file name, server sends back that JSON file.
//
// Usage:   server [<address> <port> <data-folder>]
// Default: server 127.0.0.1 8080 <folder next to server.exe>/data

#include <boost/beast/core.hpp>
#include <boost/beast/websocket.hpp>
#include <boost/asio/ip/tcp.hpp>

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

namespace beast = boost::beast;          // from <boost/beast.hpp>
namespace http = beast::http;           // from <boost/beast/http.hpp>
namespace websocket = beast::websocket;      // from <boost/beast/websocket.hpp>
namespace net = boost::asio;           // from <boost/asio.hpp>
namespace fs = std::filesystem;
using tcp = boost::asio::ip::tcp;  // from <boost/asio/ip/tcp.hpp>

// >>> CHANGED: new helper. Reads a whole file into a string.
// Returns false if the file can't be opened.
static bool read_file(const fs::path& path, std::string& out)
{
    std::ifstream in(path, std::ios::binary);
    if (!in)
        return false;
    std::ostringstream ss;
    ss << in.rdbuf();
    out = ss.str();
    return true;
}

// >>> CHANGED: new helper. Builds a small JSON error message so the client
// always receives JSON, even when something goes wrong.
static std::string make_error_json(const std::string& message)
{
    return std::string(R"({"error":")") + message + R"("})";
}

// >>> CHANGED: new helper. Only allow plain file names inside the data folder,
// so a client can't ask for "../../secret.txt".
static bool is_safe_name(const std::string& name)
{
    if (name.empty()) return false;
    if (name.find("..") != std::string::npos) return false;
    if (name.find('/') != std::string::npos) return false;
    if (name.find('\\') != std::string::npos) return false;
    return true;
}

//------------------------------------------------------------------------------

// Handles ONE connected client from start to finish (runs on its own thread).
void do_session(tcp::socket socket, fs::path data_dir)
{
    try
    {
        // Wrap the plain TCP socket in a WebSocket stream
        websocket::stream<tcp::socket> ws{ std::move(socket) };

        // Set a decorator to change the Server header of the handshake
        ws.set_option(websocket::stream_base::decorator(
            [](websocket::response_type& res)
            {
                res.set(http::field::server,
                    std::string(BOOST_BEAST_VERSION_STRING) + " json-ws-server");
            }));

        // Do the WebSocket handshake (HTTP "Upgrade" -> WebSocket)
        ws.accept();
        std::cout << "[server] client connected" << std::endl;

        for (;;)
        {
            // This buffer will hold the incoming message
            beast::flat_buffer buffer;

            // Read a message (blocks until the client sends something)
            ws.read(buffer);

            // >>> CHANGED: the original example just echoed `buffer` back.
            // Here we treat the message as a file name and send the file.
            std::string request = beast::buffers_to_string(buffer.data());
            std::cout << "[server] client asked for: " << request << std::endl;

            std::string reply;
            if (!is_safe_name(request))
            {
                reply = make_error_json("invalid file name");
            }
            else if (!read_file(data_dir / request, reply))
            {
                reply = make_error_json("file not found: " + request);
            }

            ws.text(true);                 // send as a text frame (JSON is text)
            ws.write(net::buffer(reply));  // send the JSON back
            std::cout << "[server] sent " << reply.size() << " bytes" << std::endl;
        }
    }
    catch (beast::system_error const& se)
    {
        // This indicates that the session was closed normally by the client
        if (se.code() == websocket::error::closed)
            std::cout << "[server] client disconnected" << std::endl;
        else
            std::cerr << "[server] Error: " << se.code().message() << std::endl;
    }
    catch (std::exception const& e)
    {
        std::cerr << "[server] Error: " << e.what() << std::endl;
    }
}

//------------------------------------------------------------------------------

int main(int argc, char* argv[])
{
    try
    {
        // >>> CHANGED: settings have defaults, so you can just press Run.
        std::string address_text = "127.0.0.1";
        std::string port_text = "8080";
        // Default data folder = the "data" folder next to server.exe
        fs::path data_dir = fs::absolute(argv[0]).parent_path() / "data";

        if (argc == 4)
        {
            address_text = argv[1];
            port_text = argv[2];
            data_dir = argv[3];
        }
        else if (argc != 1)
        {
            std::cerr << "Usage: server [<address> <port> <data-folder>]\n"
                << "Example:\n"
                << "    server 127.0.0.1 8080 ./data\n";
            return EXIT_FAILURE;
        }

        auto const address = net::ip::make_address(address_text);
        auto const port = static_cast<unsigned short>(std::atoi(port_text.c_str()));

        // The io_context is required for all I/O
        net::io_context ioc{ 1 };

        // The acceptor receives incoming connections
        tcp::acceptor acceptor{ ioc,{ address, port } };
        std::cout << "[server] listening on ws://" << address_text << ":" << port << "\n"
            << "[server] serving files from " << fs::absolute(data_dir) << std::endl;

        for (;;)
        {
            // This will receive the new connection
            tcp::socket socket{ ioc };

            // Block until we get a connection
            acceptor.accept(socket);

            // Launch the session, transferring ownership of the socket
            std::thread(&do_session, std::move(socket), data_dir).detach();
        }
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
}
