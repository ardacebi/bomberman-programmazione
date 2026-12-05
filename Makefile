CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LDLIBS = -lncurses

bomberman: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o bomberman $(LDLIBS)

clean:
	rm -f bomberman

.PHONY: clean
