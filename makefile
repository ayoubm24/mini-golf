CXX = g++
CXXFLAGS = -I includes -I rayincludes -Wall -std=c++23
LDFLAGS = -Llib -lraylib -Wl,-rpath=./lib -l:libGL.so.1 -lm -lpthread -ldl -lrt -lX11
SRCS = game.cpp $(wildcard src/*.cpp)

.PHONY: build run clean

build:
	$(CXX) $(CXXFLAGS) $(SRCS) -o game.out $(LDFLAGS)

run: build
	./game.out

clean:
	rm -f game.out
