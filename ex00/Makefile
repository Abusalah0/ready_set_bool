SRCS = adder.cpp
CXXFLAGS = -Wall -Wextra -Werror 
CXX = c++
OBJS = $(SRCS:.cpp=.o)
NAME = adder

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re