CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra

all: lab6

lab6: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o lab6

clean:
	rm -f lab6

.PHONY: all clean
