#include "../include/pcap.hpp"

static pcap_t *initPcap()
{
	char errbuf[PCAP_ERRBUF_SIZE];

	if (pcap_init(PCAP_CHAR_ENC_UTF_8, errbuf) == PCAP_ERROR)
	{
		std::cerr << "Inizialization error: " << errbuf << std::endl;
		std::exit(EXIT_FAILURE);
	}

	pcap_t *handle = pcap_create("lo", errbuf);
	if (!handle)
	{
		std::cerr << "Creation error: " << errbuf << std::endl;
		std::exit(EXIT_FAILURE);
	}

	if (pcap_set_immediate_mode(handle, 1) == PCAP_ERROR_ACTIVATED)
	{
		std::cerr << "Immediate mode error: " << pcap_geterr(handle) << std::endl;
		std::exit(EXIT_FAILURE);
	}	

	int status = pcap_activate(handle);
	if (status != 0)
	{
		std::cerr << "Activation warning/error: " << pcap_geterr(handle) << std::endl;
		if (status < 0)
			std::exit(EXIT_FAILURE);
	}

	return (handle);
}

void readPackets()
{
/* 	pcap_if_t *alldevs;
	pcap_findalldevs(&alldevs, errbuf);
	pcap_if_t *device;
	int i = 0;
	for (device = alldevs; device != nullptr; device = device->next)
	{
		std::cout << "Interfaccia " << ++i << std::endl;
		std::cout << "Nome: " << device->name << std::endl;
		std::cout << "Descrizione: " << (device->description ? device->description : "Nessuna") << std::endl;

		if (device->flags & PCAP_IF_UP)
			std::cout << "Stato: UP" << std::endl;
		else
			std::cout << "Stato: DOWN" << std::endl;

		std::cout << "----------------------" << std::endl;
	}
	pcap_freealldevs(alldevs); */

	pcap_t *handle = initPcap();

	struct pcap_pkthdr *header;
	const u_char *packet;
	int res;

	while (res = pcap_next_ex(handle, &header, &packet) > 0)
	{
		if (res == 0)
			continue;

		std::cout << "Captured packet of size: " << header->len << std::endl;
	}

	if (res < 0)
		std::cerr << "Capturing error: " << pcap_geterr(handle) << std::endl;

	pcap_close(handle);
}