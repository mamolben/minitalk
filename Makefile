# Variables
CC = gcc
FLAGS = -Wall -Wextra -Werror
RM = rm -f
SERVER = server
CLIENT = client
SRCS_SERVER = server.c
SRCS_CLIENT = client.c
OBJS_SERVER = $(SRCS_SERVER:.c=.o)
OBJS_CLIENT = $(SRCS_CLIENT:.c=.o)	

# Regla de compilación
all: $(SERVER) $(CLIENT)	
# Compilación del servidor y cliente
$(SERVER): $(OBJS_SERVER) minitalk.h
	$(CC) $(FLAGS) -o $(SERVER) $(OBJS_SERVER)
$(CLIENT): $(OBJS_CLIENT) minitalk.h
	$(CC) $(FLAGS) -o $(CLIENT) $(OBJS_CLIENT)
# Limpieza de archivos objeto y ejecutables
clean:
	$(RM) $(OBJS_SERVER) $(OBJS_CLIENT)
# Limpieza completa
fclean: clean
	$(RM) $(SERVER) $(CLIENT)
re: fclean all
# Prevención de conflictos con archivos y directorios
.PHONY: all clean fclean re