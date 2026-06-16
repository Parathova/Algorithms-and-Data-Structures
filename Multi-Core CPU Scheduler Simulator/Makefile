CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

SRCS := main.cpp CPU.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := a.out
TARFILE := ptolouas_p1.tar.gz
EXTRA := ptolouas_design_p1.pdf passcode.txt CPU.h

.PHONY: all clean dist

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

%.o: %.cpp CPU.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARFILE)

dist: all
	tar -czf $(TARFILE) Makefile main.cpp CPU.cpp CPU.h $(EXTRA) $(TARGET)