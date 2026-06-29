#include <iostream>
#include <thread>
#include <string>

#include "tlsserver.hpp"

Network::TlsServer tlsserver;

void MsgRecvCallback(void *const data,
                     ssize_t &dataSize,
                     const Network::TlsSocket &client)
{
    (void)client; // Suppress unused parameter warning

    std::string message(static_cast<char *>(data), dataSize);

    std::cout << "[CLIENT] " << message << std::endl;
}

int main()
{
    const std::string cert = "../certs/server_cert.crt";
    const std::string key = "../certs/server_key.key";
    const std::string cacert = "../certs/rootCA.crt";

    const std::string serveraddr = "0.0.0.0";
    int serverport = 9000;

    char buffer[4096];

    std::cout << "\n==========================================\n";
    std::cout << "        Secure LAN Terminal\n";
    std::cout << "==========================================\n";
    std::cout << "Listening on "
              << serveraddr
              << ":"
              << serverport
              << std::endl;

    if (!tlsserver.tls_create(serverport,
                              serveraddr,
                              cert,
                              key,
                              cacert))
    {
        std::cerr << "Failed to start TLS server.\n";
        return -1;
    }

    std::thread serverThread(
        &Network::TlsServer::tls_start_server,
        &tlsserver,
        &MsgRecvCallback,
        buffer,
        sizeof(buffer));

    serverThread.join();

    return 0;
}
