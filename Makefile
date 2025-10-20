# Ejecutables
NAME_SERVER = server
NAME_CLIENT = client
NAME_SERVER_BONUS = server_bonus
NAME_CLIENT_BONUS = client_bonus

# Compilador y flags
CC = gcc
CFLAGS = -Wall -Wextra -Werror
RM = rm -f

# Directorios
SRCDIR = src
INCDIR = include

# Fuentes
SRC_SERVER = $(SRCDIR)/server.c $(SRCDIR)/libft.c
SRC_CLIENT = $(SRCDIR)/client.c $(SRCDIR)/libft.c
SRC_SERVER_BONUS = $(SRCDIR)/server_bonus.c $(SRCDIR)/libft.c
SRC_CLIENT_BONUS = $(SRCDIR)/client_bonus.c $(SRCDIR)/libft.c

# Objetos
OBJS_SERVER = $(SRC_SERVER:.c=.o)
OBJS_CLIENT = $(SRC_CLIENT:.c=.o)	
OBJS_SERVER_BONUS = $(SRC_SERVER_BONUS:.c=.o)
OBJS_CLIENT_BONUS = $(SRC_CLIENT_BONUS:.c=.o)

# Regla de compilación
all: $(NAME_SERVER) $(NAME_CLIENT)

# Compilación de ejecutables
$(NAME_SERVER): $(OBJS_SERVER)
	$(CC) $(CFLAGS) -I$(INCDIR) -o $@ $^
$(NAME_CLIENT): $(OBJS_CLIENT)
	$(CC) $(CFLAGS) -I$(INCDIR) -o $@ $^
$(NAME_SERVER_BONUS): $(OBJS_SERVER_BONUS)
	$(CC) $(CFLAGS) -I$(INCDIR) -o $@ $^
$(NAME_CLIENT_BONUS): $(OBJS_CLIENT_BONUS)
	$(CC) $(CFLAGS) -I$(INCDIR) -o $@ $^

# Regla para compilar archivos .c a .o
%.o: %.c
    $(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

# Regla para bonus	
bonus: $(NAME_SERVER_BONUS) $(NAME_CLIENT_BONUS)

# Reglas de limpieza
clean:
	$(RM) $(OBJS_SERVER) $(OBJS_CLIENT) $(OBJS_SERVER_BONUS) $(OBJS_CLIENT_BONUS)
fclean: clean
	$(RM) $(NAME_SERVER) $(NAME_CLIENT) $(NAME_SERVER_BONUS) $(NAME_CLIENT_BONUS)
re: fclean all

# Objetivos que no son archivos
.PHONY: all clean fclean re bonus