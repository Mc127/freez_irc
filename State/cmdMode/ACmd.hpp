#pragma once

#include <vector>
#include <string>
#include <sstream>

class Server{};
class Client{};

struct cmdCtx
{
	Client *client;
	std::string cmdName;
	std::vector<std::string> params;
	std::string lastArg;
};


class ACmd
{
	protected:
		Server &server;
		bool reqRegister;

	public:
		static std::vector<std::string> split(std::string &str, char del);
		ACmd(Server &server, bool reqRegister);
		virtual void execute(cmdCtx &ctx) = 0;
    	static std::string numeric(Client &client, char *code, const std::string &params, const std::string &message);
		static std::string message(Client &client, const std::string &command, const std::string &params);
		static std::string ClientPrefix(Client *client);
};