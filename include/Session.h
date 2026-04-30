#pragma once

#include <asio.hpp>
#include <memory>
#include <string>

class Session : public std::enable_shared_from_this<Session> {
	private:
		asio::ip::tcp::socket socket_;
		asio::steady_timer idle_timer_;   // For future idle timeout stretch goal
		std::string remote_address_;
		static constexpr std::size_t max_length = 1024;
		char data_[max_length]{};

		asio::awaitable<void> run();
		asio::awaitable<void> do_read();
		void handle_error( const std::string &operation, const asio::error_code &ec );

	public:
		explicit Session( asio::ip::tcp::socket socket );
		~Session();

		void start();
};
