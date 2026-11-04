CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17
NAME = conjunctive_normal_form
SRCS = boolean_eval.cpp conjunctive_normal_form.cpp main.cpp negation_normal_form.cpp
OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(DEPS)

test: $(NAME)
	./$(NAME)

clean:
	$(RM) $(OBJS) $(DEPS)

fclean: clean
	$(RM) $(NAME)

re: fclean
	$(MAKE) all

.PHONY: all test clean fclean re
