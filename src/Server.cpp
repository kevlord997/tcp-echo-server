#include "Server.h"
#include "Session.h"
#include <iostream>

Server::Server(asio::io_context& io_context, short port)
	: io_context_(io_context)
	, acceptor_(io_context, asio::ip::tcp::endpoint(asio::ip::tcp::v4(), port))
	, signals_(io_context, SIGINT, SIGTERM)
{
	signals_.async_wait([this](auto, int signal) {
		std::cout << "\nReceived signal " << signal << ". Shutting down gracefully...\n";
		stop();
	});
}

asio::awaitable<void> Server::do_accept() {
	try {
		while (running_) {
			auto socket = co_await acceptor_.async_accept(asio::use_awaitable);
			auto session = std::make_shared<Session>(std::move(socket));
			session->start();
		}
	} catch (const std::exception& e) {
		if (running_) {
			std::cerr << "Accept error: " << e.what() << "\n";
		}
	}
}

void Server::start() {
	asio::co_spawn(io_context_, do_accept(), asio::detached);
}

void Server::stop() {
	running_ = false;
	asio::error_code ec;
	acceptor_.close(ec);
}
