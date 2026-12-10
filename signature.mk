# Run with: make -f signature.mk signature_compare
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

signature_compare: signature_compare.cpp loot_route.cpp input.cpp greedy_sort.cpp greedy_heap.cpp knapsack.cpp \
           loot_route.hpp input.hpp knapsack.hpp greedy_sort.hpp greedy_heap.hpp greedy_common.hpp
	$(CXX) $(CXXFLAGS) signature_compare.cpp loot_route.cpp input.cpp \
	    greedy_sort.cpp greedy_heap.cpp knapsack.cpp -o signature_compare

loot_demo: loot_demo.cpp loot_route.cpp input.cpp greedy_sort.cpp greedy_heap.cpp \
           loot_route.hpp input.hpp knapsack.hpp greedy_sort.hpp greedy_heap.hpp greedy_common.hpp
	$(CXX) $(CXXFLAGS) loot_demo.cpp loot_route.cpp input.cpp \
	    greedy_sort.cpp greedy_heap.cpp -o loot_demo

.PHONY: clean_signature
clean_signature:
	rm -f loot_demo signature_compare
