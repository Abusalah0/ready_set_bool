SRCS = boolean_eval.cpp truth_table.cpp main.cpp
CXXFLAGS = -Wall -Wextra -Werror 
CXX = c++
OBJS = $(SRCS:.cpp=.o)
NAME = truth_table

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re