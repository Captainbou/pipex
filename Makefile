NAME = pipex
NAME_B = pipex_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRC = pipex.c pipex_utils.c exit.c ft_split_pipex.c
SRC_B = bonus/exit_bonus.c bonus/pipex_utils_bonus.c bonus/pipex_bonus.c
OBJ = $(SRC:.c=.o)
OBJ_B = $(SRC_B:.c=.o)

all: libft $(NAME)
	
$(NAME): $(OBJ) 
	$(CC) $(CFLAGS) $(OBJ) libft/libft.a -o $(NAME)

$(NAME_B): $(OBJ_B) 
	$(CC) $(CFLAGS) $(OBJ_B) libft/libft.a -o $(NAME_B)


%.o: %.c pipex.h
	$(CC) $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c bonus/pipex_bonus.h
	$(CC) $(CFLAGS) -c $< -o $@
	
bonus: libft $(NAME_B)

libft:
	make -C libft

clean:
	make clean -C libft
	rm -f $(OBJ) $(OBJ_B)

fclean: clean
	make fclean -C libft
	rm -f $(NAME) $(NAME_B)

re: fclean all


.PHONY: clean libft