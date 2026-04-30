#pragma once

#include <asio.hpp>
#include <memory>
#include <vector>

class Server {
	private:
		asio::io_context& io_context_;
		asio::ip::tcp::acceptor acceptor_;
		asio::signal_set signals_;
		bool running_ = true;

		asio::awaitable<void> do_accept();
		void handle_accept(std::shared_ptr<class Session> session, const asio::error_code& ec);

	public:
		Server(asio::io_context& io_context, short port);
		void start();
		void stop();
};