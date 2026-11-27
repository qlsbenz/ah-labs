CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic -pthread

.PHONY: all run clean

all: lab4

lab4: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o lab4

run: lab4
	./lab4

clean:
	rm -f lab4
