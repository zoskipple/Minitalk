
CC = gcc
CFLAGS = -Wall -Wextra -Werror
CLIENT_SRC = client.c
SERVER_SRC = server.c
LIBFT_PATH = libft
LIBFT = $(LIBFT_PATH)/libft.a
CLIENT = client
SERVER = server


all: $(CLIENT) $(SERVER)

$(CLIENT): $(CLIENT_SRC) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $(CLIENT_SRC) -L$(LIBFT_PATH) -lft

$(SERVER): $(SERVER_SRCS) $(LIBFT)
	$(CC) $(CFLAGS) -o $@ $(SERVER_SRC) -L$(LIBFT_PATH) -lft

$(LIBFT):
	make -C $(LIBFT_PATH)



clean:
	make -C $(LIBFT_PATH) clean

fclean: clean
	make -C $(LIBFT_PATH) fclean
	rm -f $(CLIENT) $(SERVER) # Ajustada para remover apenas os executáveis obrigatórios

re: fclean all

.PHONY: all clean fclean re 