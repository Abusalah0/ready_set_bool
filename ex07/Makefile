SRCS = boolean_eval.cpp  main.cpp  sat.cpp  truth_table.cpp
CXXFLAGS = -Wall -Wextra -Werror 
CXX = c++
OBJS = $(SRCS:.cpp=.o)
NAME = sat

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

clean:
	$(RM) $(OBJS)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re