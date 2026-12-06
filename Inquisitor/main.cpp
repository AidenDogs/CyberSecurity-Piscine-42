#include "include/parsing.hpp"
#include "include/pcap.hpp"

int main(int argc, char **argv)
{
	checkArgs(argc, argv);
	readPackets();
}