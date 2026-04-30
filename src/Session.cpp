#include "Session.h"
#include <iostream>
#include <format>

Session::Session(asio::ip::tcp::socket socket)
	: socket_(std::move(socket))
	, idle_timer_(socket_.get_executor())
{
	auto endpoint = socket_.remote_endpoint();
	remote_address_ = std::format("{}:{}",
		endpoint.address().to_string(), endpoint.port());
}

Session::~Session() {
	std::cout << "[" << remote_address_ << "] Session destroyed\n";
}

asio::awaitable<void> Session::run() {
	try {
		std::cout << "[" << remote_address_ << "] Client connected\n";

		while (true) {
			co_await do_read();
		}
	} catch (const std::exception& e) {
		handle_error("run", asio::error_code{});
	}
}

asio::awaitable<void> Session::do_read() {
	auto n = co_await socket_.async_read_some(
		asio::buffer(data_, max_length), asio::use_awaitable);

	// Echo back exactly what was received
	co_await asio::async_write(socket_,
		asio::buffer(data_, n), asio::use_awaitable);

	co_return;
}

void Session::handle_error(const std::string& operation, const asio::error_code& ec) {
	if (ec == asio::error::eof || ec == asio::error::connection_reset) {
		std::cout << "[" << remote_address_ << "] Client disconnected\n";
	} else if (ec) {
		std::cerr << "[" << remote_address_ << "] Error in " << operation
				  << ": " << ec.message() << "\n";
	}
}

void Session::start() {
	asio::co_spawn(
		socket_.get_executor(),
		[self = shared_from_this()]() -> asio::awaitable<void> {
			co_await self->run();
		}, asio::detached);
}
