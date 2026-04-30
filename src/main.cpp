#include "Server.h"
#include <asio.hpp>
#include <iostream>

int main(int argc, char* argv[]) {
	try {
		short port = 8080;
		if (argc > 1) {
			port = std::atoi(argv[1]);
		}

		asio::io_context io_context;

		Server server(io_context, port);
		server.start();

		std::cout << "TCP Echo Server listening on port " << port << "...\n";
		std::cout << "Press Ctrl+C to stop.\n";

		io_context.run();
	} catch (const std::exception& e) {
		std::cerr << "Exception: " << e.what() << "\n";
		return 1;
	}
	std::cout << "Prob GO\n";
	return 0;
}