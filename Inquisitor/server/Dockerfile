FROM ubuntu:24.04

RUN apt-get update && \
	DEBIAN_FRONTEND=noninteractive apt-get install -y vsftpd && \
	apt-get clean && rm -rf /var/lib/apt/lists/*

RUN mkdir -p /var/run/vsftpd/empty /home/ftpuser/ftp/files && \
	useradd -m -d /home/ftpuser -s /bin/bash ftpuser && \
	echo "ftpuser:ftp123" | chpasswd && \
	chown root:root /home/ftpuser/ftp && \
	chmod 755 /home/ftpuser/ftp && \
	chown ftpuser:ftpuser /home/ftpuser/ftp/files

COPY vsftpd.conf /etc/vsftpd.conf

EXPOSE 20 21 40000-40010

CMD ["/usr/sbin/vsftpd", "/etc/vsftpd.conf"]