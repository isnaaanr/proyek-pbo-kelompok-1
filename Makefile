# Makefile proyek AMR (C++17)
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -pedantic -O2
SRC      := $(wildcard src/*.cpp)
OBJ      := $(patsubst src/%.cpp,out/%.o,$(SRC)) out/Main.o
BIN      := out/main

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ)

out/%.o: src/%.cpp | out
	$(CXX) $(CXXFLAGS) -c $< -o $@

out/Main.o: test/Main.cpp | out
	$(CXX) $(CXXFLAGS) -c $< -o $@

out:
	mkdir -p out

run: $(BIN)
	./$(BIN)

clean:
	rm -rf out simulasi.html

.PHONY: all run clean
