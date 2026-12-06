#include "include/common.h"
#include "include/print.h"
#include "include/install.h"
#include <signal.h>
#include <stdbool.h>

void start(char **argv)
{
	//char **toProtect;
	(void)argv;
	while (1)
	{
		//TODO: Insert daemon code here.
		syslog (LOG_NOTICE, "Iron dome daemon started.");
		sleep (20);
		break;
	}

	syslog (LOG_NOTICE, "Iron dome daemon terminated.");
	closelog();

	return EXIT_SUCCESS;
}

static void checkArgError(int argc)
{
	if (argc < 2)
	{
		printError("Invalid number of argument\n");
		exit(1);
	}

	struct utsname sysInfo;
	if (uname(&sysInfo) == -1)
	{
		printError("Failed to retrieve system information\n");
		exit(1);
	}

	if (strcmp(sysInfo.sysname, "Linux") != 0)
	{
		printError("This program must be run on Linux platform\n");
		exit(1);
	}

	if (geteuid() != 0)
	{
		printError("The program must be run as root\n");
		exit(1);
	}
}


int main (int argc, char **argv)
{
	checkArgError(argc);
	if (hasFlag(argv, "--install") == 0)
	{
		if (install() != 0)
			return (1);
		return (0);
	}

	if (hasFlag(argv, "--uninstall") == 0)
	{
		if (uninstall() != 0)
			return (1);
		return (0);
	}

	if (daemonize() == -1)
		return (1);

	start(argv);
	return (0);
}