#simple Makefile for RTS Pathfinding

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = RTSPathfinding
SOURCES = main.cpp BattlefieldMap.cpp PathFinder.cpp
OBJECTS = $(SOURCES:.cpp=.o)

#default build
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

#compile .cpp to .o
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Test target
test: test.cpp BattlefieldMap.o PathFinder.o
	$(CXX) $(CXXFLAGS) -o test test.cpp BattlefieldMap.o PathFinder.o

# Run tests
run-tests: test
	./test

# Clean up
clean:
	rm -f $(TARGET) $(OBJECTS) test

.PHONY: clean test run-tests