SRCS = boolean_eval.cpp main.cpp
CXXFLAGS = -Wall -Wextra -Werror 
CXX = c++
OBJS = $(SRCS:.cpp=.o)
NAME = bool_eval

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re