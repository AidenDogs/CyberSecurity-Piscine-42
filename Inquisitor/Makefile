COMPOSE = docker compose
NAME = inquisitor

SRC = 	main.cpp \
		src/*.cpp

CC = c++

all: $(NAME) #up

$(NAME): $(SRC)
	$(CC) $^ -o $(NAME) -lpcap

fclean: clean
		rm -rf $(NAME)

re: fclean all

build:
	$(COMPOSE) build

# Build and start containers
up:
	$(COMPOSE) up -d --build

# Stop containers
stop:
	$(COMPOSE) stop

# Start existing containers
start:
	$(COMPOSE) start

# Restart containers
restart:
	$(COMPOSE) restart

# Stop and remove containers and network
down:
	$(COMPOSE) down

# Remove containers, network and images
clean:
	$(COMPOSE) down --rmi local --volumes --remove-orphans

# Show container status
ps:
	$(COMPOSE) ps

# Follow logs
logs:
	$(COMPOSE) logs -f

# Follow server logs
server-logs:
	$(COMPOSE) logs -f server

# Open server shell
server:
	$(COMPOSE) exec server bash

# Open client shell
client:
	$(COMPOSE) exec client bash

# Test network connectivity from client to server
test:
	$(COMPOSE) exec client bash -c "ping -c 4 192.168.0.12"

# Display container IP addresses
ips:
	@docker inspect -f '{{.Name}}: {{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' ftp-server ftp-client

.PHONY: all build up down restart stop start clean logs ps server client test