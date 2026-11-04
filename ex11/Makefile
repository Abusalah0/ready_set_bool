CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++17
NAME = reverse_map
SRCS = main.cpp reverse_map.cpp
OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS) ../ex10/curve.cpp
	$(CXX) $(CXXFLAGS) $(OBJS) ../ex10/curve.cpp -o $@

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
