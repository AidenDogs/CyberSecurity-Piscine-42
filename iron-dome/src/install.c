#include "../include/common.h"
#include "../include/print.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#define SERVICE_NAME "irondome.service"
#define SERVICE_PATH "/etc/systemd/system/" SERVICE_NAME

int hasFlag(char **argv, const char *flag)
{
	int i = 0;
	int check = 1;
	while (argv[i])
	{
		if (strcmp(argv[i], flag) == 0)
		{
			check = 0;
			break;
		}
		i++;
	}

	if (check == 1)
		return (1);
	return (0);
}

int install()
{
	char exe_path[PATH_MAX];
	ssize_t len;
	FILE *fp;

	len = readlink("/proc/self/exe", exe_path, sizeof(exe_path) - 1);
	if (len == -1)
	{
		perror("readlink");
		return (-1);
	}
	exe_path[len] = '\0';

	fp = fopen(SERVICE_PATH, "w");
	if (!fp)
	{
		perror("fopen");
		return (-1);
	}

	fprintf(fp,
		"[Unit]\n"
		"Description=Iron Dome Service\n"
		"After=network.target\n\n"
		"[Service]\n"
		"ExecStart=%s /home/user/infection\n"
		"Restart=on-failure\n"
		"RestartSec=5\n\n"
		"[Install]\n"
		"WantedBy=multi-user.target\n",
		exe_path);

	fclose(fp);

	if (system("systemctl daemon-reload") != 0 || system("systemctl enable --now irondome.service") != 0)
	{
		printError("Error activating service with systemctl\n");
		return (-1);
	}

	printf("Iron dome installed successfully!\n");
	return (0);
}

int uninstall()
{
	if (geteuid() != 0)
	{
		fprintf(stderr, "Errore: esegui il comando con sudo per disinstallare il servizio.\n");
		return (-1);
	}

	system("systemctl disable --now " SERVICE_NAME " 2>/dev/null");

	if (unlink(SERVICE_PATH) != 0)
	{
		perror("Rimozione file di servizio fallita");
		return (-1);
	}

	system("systemctl daemon-reload");
	system("systemctl reset-failed 2>/dev/null");

	printf("Iron dome uninstalled successfully!\n");
	return (0);
}