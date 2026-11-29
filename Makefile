CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic -O2

.PHONY: all test clean

all: payroll

payroll: main.o payroll.o
	$(CXX) $(CXXFLAGS) -o $@ main.o payroll.o

main.o: main.cpp payroll.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o $@

payroll.o: payroll.cpp payroll.h
	$(CXX) $(CXXFLAGS) -c payroll.cpp -o $@

tests/test_payroll: tests/test_payroll.cpp payroll.cpp payroll.h
	$(CXX) $(CXXFLAGS) -I. -o $@ tests/test_payroll.cpp payroll.cpp

test: tests/test_payroll
	./tests/test_payroll

clean:
	rm -f payroll main.o payroll.o tests/test_payroll
