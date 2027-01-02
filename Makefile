CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
LDLIBS = -lncurses

SRCS = main.cpp Player.cpp Bomb.cpp Enemy.cpp Level.cpp LevelList.cpp Menu.cpp
HDRS = Player.hpp Bomb.hpp Enemy.hpp Level.hpp LevelList.hpp Menu.hpp

bomberman: $(SRCS) $(HDRS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o bomberman $(LDLIBS)

clean:
	rm -f bomberman

.PHONY: clean
