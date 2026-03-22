CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

all: myshell myantipgravityshell

myshell: myshell.cpp
	$(CXX) $(CXXFLAGS) -o myshell myshell.cpp

myantipgravityshell: myantipgravityshell.cpp
	$(CXX) $(CXXFLAGS) -o myantipgravityshell myantipgravityshell.cpp

clean:
	rm -f myshell myantipgravityshell
