# Run with: make -f signature.mk
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

loot_demo: loot_demo.cpp loot_route.cpp input.cpp greedy_sort.cpp greedy_heap.cpp \
           loot_route.hpp input.hpp knapsack.hpp greedy_sort.hpp greedy_heap.hpp greedy_common.hpp
	$(CXX) $(CXXFLAGS) loot_demo.cpp loot_route.cpp input.cpp \
	    greedy_sort.cpp greedy_heap.cpp -o loot_demo

.PHONY: clean_signature
clean_signature:
	rm -f loot_demo
