##
## EPITECH PROJECT, 2025
## MyGKrellm
## File description:
## Makefile
##

NAME		=	MyGKrellm

SRC			=	src/main.cpp	\
				src/module/Systeme_info.cpp	\
				src/graphical/ncurses/NCurses.cpp	\
				src/graphical/ncurses/NWrapper.cpp	\
				src/graphical/SFML.cpp	\
				src/graphical/SFML/Sprite.cpp	\
				src/graphical/SFML/Text.cpp	\
				src/graphical/SFML/ProgressBar.cpp

OBJ			=	$(SRC:.cpp=.o)
CXXFLAGS	+=	-std=c++20 -Wall -Wextra -Werror
LDLIBS		+=	-lncurses -lsfml-graphics -lsfml-window -lsfml-system

all:	$(NAME)

$(NAME):	$(OBJ)
	$(CXX) $(LDFLAGS) -o $(NAME) $(OBJ) $(LDLIBS)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
