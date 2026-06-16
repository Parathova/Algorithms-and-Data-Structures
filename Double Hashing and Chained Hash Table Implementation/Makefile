CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

SRCS := main.cpp block.cpp chain_hash.cpp double_hash.cpp
OBJS := $(SRCS:.cpp=.o)
TARGET := a.out
TARFILE := ptolouas_p2.tar.gz
EXTRA := ptolouas_design_p2.pdf block.h chain_hash.h double_hash.h

.PHONY: all clean dist

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS)

%.o: %.cpp block.h chain_hash.h double_hash.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET) $(TARFILE)

dist: all
	tar -czf $(TARFILE) \
		Makefile \
		main.cpp block.cpp chain_hash.cpp double_hash.cpp \
		block.h chain_hash.h double_hash.h \
		$(EXTRA)
