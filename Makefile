CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LDLIBS = -lncurses

bomberman: main.cpp Player.cpp Player.hpp
	$(CXX) $(CXXFLAGS) main.cpp Player.cpp -o bomberman $(LDLIBS)

clean:
	rm -f bomberman

.PHONY: clean

