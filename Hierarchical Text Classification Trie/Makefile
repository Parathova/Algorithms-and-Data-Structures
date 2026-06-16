CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SRC = main.cpp trie.cpp node.cpp illegal_exception.cpp ece250_socket.cpp

all: a.out

a.out: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC)

clean:
	rm -f a.out *.o
