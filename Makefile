##
## EPITECH PROJECT, 2026
## Makefile
## File description:
## panoramix
##

SRC     =   src/main.c \
			src/parsing/parse_args.c \
			src/battle/handle_battle.c \
			src/battle/start_battle.c \
			src/villager/villager_constants.c \
			src/villager/villager_thread.c \
			src/druid/druid_constants.c \
			src/druid/druid_thread.c \

CC     =   epiclang

OBJ     =   $(SRC:.c=.o)

NAME    =   panoramix

CFLAGS = -Wextra -Wall -I ./include/ -lpthread

.SILENT:

all:    $(NAME)

$(NAME):    $(OBJ)
	$(CC) -o $(NAME) $(OBJ) $(CFLAGS)
	@echo "[OK] Binary '$(NAME)' compiled successfully."

clean:
	rm -f $(OBJ)
	@echo "[INFO] Object files removed."

fclean: clean
	rm -f $(NAME)
	@echo "[INFO] Binary '$(NAME)' removed."

re: fclean all
	@echo "[INFO] Project rebuilt successfully."
