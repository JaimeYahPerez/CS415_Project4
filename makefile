CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

CORE_OBJS = input.o knapsack.o greedy_sort.o greedy_heap.o
P3_OBJS = main.o $(CORE_OBJS)

.DEFAULT_GOAL := p3
p3: $(P3_OBJS)
	$(CXX) $(CXXFLAGS) $(P3_OBJS) -o $@

main.o: main.cpp input.hpp knapsack.hpp greedy_sort.hpp greedy_heap.hpp
input.o: input.cpp input.hpp knapsack.hpp
knapsack.o: knapsack.cpp knapsack.hpp
greedy_sort.o: greedy_sort.cpp greedy_sort.hpp greedy_common.hpp knapsack.hpp
greedy_heap.o: greedy_heap.cpp greedy_heap.hpp greedy_common.hpp knapsack.hpp

clean:
	rm -f $(P3_OBJS) p3

.PHONY: clean
