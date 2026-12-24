NAME	=	chess

SRC	=	chess.c						\
		board/board.c				\
		display/display_all.c		\
		display/display_infos.c		\
		display/display_pawn.c		\
		display/display_rook.c		\
		display/display_bishop.c	\
		display/display_queen.c		\
		display/display_knight.c	\
		display/display_king.c		\
		design/pieces.c				\
		move/move_cursor.c			\
		move/move_pawn.c			\
		move/move_pieces.c			\
		move/move_rook.c			\
		move/move_bishop.c			\
		move/move_queen.c			\
		move/move_knight.c			\
		move/move_king.c			\
		tools/colors.c				\
		tools/select.c				\
		check/is_check.c

OBJ	=	$(SRC:.c=.o)

CC	=	cc
CFLAGS	=	-std=c11 -D_XOPEN_SOURCE_EXTENDED -Wall -Wextra
LDLIBS	=	-lncursesw

all: $(NAME)

$(NAME):	$(OBJ)
	$(CC) $(OBJ) -o $(NAME) $(LDLIBS)

$(OBJ):	all.h

clean:
	rm -f $(OBJ)

fclean:	clean
	rm -f $(NAME)

re:	fclean all

.PHONY:	all clean fclean re
