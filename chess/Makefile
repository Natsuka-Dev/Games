NAME	=	chess

SRC	=	chess.c				\
		board/board.c		\
		board/select.c		\
		tools/colors.c		\
		tools/user_infos.c		\
		design/pieces.c		\
		board/move_cursor.c	\
		board/display.c

OBJ	=	$(SRC:.c=.o)

CC	=	cc
CFLAGS	=	-std=c11 -D_XOPEN_SOURCE_EXTENDED -Wall -Wextra
LDLIBS	=	-lncursesw

all: $(NAME)
	rm -f *.o

$(NAME):	$(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDLIBS)

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
