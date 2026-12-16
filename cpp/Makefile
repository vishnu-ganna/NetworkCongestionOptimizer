# -ffp-contract=off keeps floating-point arithmetic identical to Java (no FMA fusion).
CXX      ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -ffp-contract=off

all: main

main: Main.cpp $(wildcard *.hpp)
	$(CXX) $(CXXFLAGS) Main.cpp -o main

run: main
	./main

clean:
	rm -f main experiment_results.csv

.PHONY: all run clean
