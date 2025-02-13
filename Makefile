NAME = pipex
NAME_B = pipex_bonus
CC = cc
CFLAGS = -Wall -Wextra -Werror
SRC = mandatory/pipex.c mandatory/pipex_utils.c mandatory/exit.c mandatory/ft_split_pipex.c mandatory/processes.c mandatory/process_utils.c
SRC_B = bonus/exit_bonus.c bonus/processes_bonus.c bonus/heredoc_bonus.c bonus/pipex_utils_bonus.c bonus/pipex_bonus.c bonus/process_utils_bonus.c bonus/ft_split_pipex_bonus.c
OBJ = $(SRC:.c=.o)
OBJ_B = $(SRC_B:.c=.o)

all: libft $(NAME)
	
bonus: libft $(NAME_B)

$(NAME): $(OBJ) 
	$(CC) $(CFLAGS) $(OBJ) libft/libft.a -o $(NAME)

$(NAME_B): $(OBJ_B) 
	$(CC) $(CFLAGS) $(OBJ_B) libft/libft.a -o $(NAME_B)

mandatory/%.o: mandatory/%.c mandatory/pipex.h libft/libft.a
	$(CC) $(CFLAGS) -c $< -o $@

bonus/%.o: bonus/%.c bonus/pipex_bonus.h libft/libft.a
	$(CC) $(CFLAGS) -c $< -o $@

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