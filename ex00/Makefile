NAME = converter

SRC = main.cpp src/ScalarConverter.cpp

CPP = c++ 

CPPFLAGS = -Wall -Wextra -Werror -std=c++98

OBJ = $(SRC:.cpp=.o)

COMPILE = $(CPP) $(CPPFLAGS)

all: $(NAME)

$(NAME): $(OBJ)
	$(COMPILE) -o $(NAME) $(OBJ)

%.o: %.cpp
	$(COMPILE) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re