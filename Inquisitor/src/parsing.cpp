#include "../include/common.hpp"

static void checkIP(const char *ip)
{
	struct sockaddr_in sa;
	if (inet_pton(AF_INET, ip, &(sa.sin_addr)) != 1)
	{
		std::cerr << "IP: " << ip << " is invalid" << std::endl;
		std::exit(EXIT_FAILURE);
	}
}

static void checkMAC(const char *mac)
{
	static const std::regex pattern(R"(^([0-9A-Fa-f]{2}:){5}[0-9A-Fa-f]{2}$)");
	if (!std::regex_match(mac, pattern))
		{
		std::cerr << "IP: " << mac << " is invalid" << std::endl;
		std::exit(EXIT_FAILURE);
	}
}

void checkArgs(int argc, char **argv)
{
	if (argc < 5)
	{
		std::cerr << "Inquisitor must take at least these 4 parameters: <IP-src> <MAC-src> <IP-target> <MAC-target>" << std::endl;
		std::exit(EXIT_FAILURE);
	}

	struct utsname sysInfo;
	if (uname(&sysInfo) == -1)
	{
		std::cerr << "Failed to retrieve system information" << std::endl;
		std::exit(EXIT_FAILURE);
	}

	if (std::strcmp(sysInfo.sysname, "Linux") != 0)
	{
		std::cerr << sysInfo.sysname<< std::endl; 
		std::cerr << "This program must be run on Linux platform" << std::endl;
		std::exit(EXIT_FAILURE);
	}

	checkIP(argv[1]);
	checkMAC(argv[2]);
	checkIP(argv[3]);
	checkMAC(argv[4]);
}