CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -g

.PHONY: all test clean

all: rbt-first rbt-tests

rbt-first: RedBlackTree.cpp RedBlackTree.h RedBlackTreeTestsFirstStep.cpp
	$(CXX) $(CXXFLAGS) RedBlackTree.cpp RedBlackTreeTestsFirstStep.cpp -o rbt-first

rbt-tests: RedBlackTree.cpp RedBlackTree.h RedBlackTreeTests.cpp
	$(CXX) $(CXXFLAGS) RedBlackTree.cpp RedBlackTreeTests.cpp -o rbt-tests

test: all
	./rbt-first
	./rbt-tests

clean:
	rm -f rbt-first rbt-tests
	rm -rf rbt-first.dSYM rbt-tests.dSYM

speed:
	g++ -std=c++11 -Wall -Wextra -g RedBlackTree.cpp SpeedTest.cpp -o speed-test