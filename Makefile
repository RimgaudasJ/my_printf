CC ?= gcc
CFLAGS ?= -Wall -Wextra -Werror

NAME := my_prinf
SRC := my_prinf.c
OBJ := $(SRC:.c=.o)

ifeq ($(OS),Windows_NT)
EXE := .exe
RM := del /Q
RUN_CMD := .\\$(NAME)$(EXE)
else
EXE :=
RM := rm -f
RUN_CMD := ./$(NAME)$(EXE)
endif

.PHONY: all clean fclean re run

all: $(NAME)$(EXE)

$(NAME)$(EXE): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)$(EXE)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: $(NAME)$(EXE)
	$(RUN_CMD)

clean:
	$(RM) $(OBJ)

fclean: clean
	$(RM) $(NAME)$(EXE)

re: fclean all
