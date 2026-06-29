#include <iostream>
#include <string>

#include "tlsclient.hpp"

int main(int argc, char *argv[])
{
    const std::string cert = "../certs/client_cert.crt";
    const std::string key = "../certs/client_key.key";
    const std::string cacert = "../certs/rootCA.crt";

    const std::string serverip = "172.16.184.157";
    int serverport = 9000;

    if (argc > 1)
        serverport = atoi(argv[1]);

    Network::TlsClient tlsclient;

    if (!tlsclient.tls_create(0, "0.0.0.0", cert, key, cacert))
    {
        std::cerr << "Failed to create TLS client.\n";
        return -1;
    }

    if (!tlsclient.tls_connect(serverport, serverip))
    {
        std::cerr << "Failed to connect to server.\n";
        return -1;
    }

    std::cout << "\n=====================================\n";
    std::cout << "      Secure TLS Client\n";
    std::cout << "=====================================\n";
    std::cout << "Connected to " << serverip << ":" << serverport << "\n";
    std::cout << "Type 'quit' to exit.\n\n";

    std::string message;

    while (true)
    {
        std::cout << "> ";
        std::getline(std::cin, message);

        if (message == "quit")
            break;

        if (message.empty())
            continue;

        size_t sent = tlsclient.tls_send(message.c_str(), message.length());

        if (sent != message.length())
        {
            std::cerr << "Failed to send message.\n";
            break;
        }
    }

    std::cout << "Connection Closed.\n";
    return 0;
}
