# Rebuild signature: make -f signature.mk clean_signature && make -f signature.mk
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SIGNATURE_SRCS = signature_compare.cpp distance_penalty.cpp loot_route.cpp \
                 input.cpp greedy_sort.cpp greedy_heap.cpp knapsack.cpp
SIGNATURE_HDRS = distance_penalty.hpp loot_route.hpp input.hpp knapsack.hpp \
                 greedy_sort.hpp greedy_heap.hpp greedy_common.hpp

signature_compare: $(SIGNATURE_SRCS) $(SIGNATURE_HDRS)
	$(CXX) $(CXXFLAGS) $(SIGNATURE_SRCS) -o signature_compare

# Legacy C1 routing demo retained for reference; no longer used for C2 comparisons.
loot_demo: loot_demo.cpp loot_route.cpp input.cpp greedy_sort.cpp greedy_heap.cpp \
           $(SIGNATURE_HDRS)
	$(CXX) $(CXXFLAGS) loot_demo.cpp loot_route.cpp input.cpp \
	    greedy_sort.cpp greedy_heap.cpp -o loot_demo

.PHONY: clean_signature
clean_signature:
	rm -f loot_demo signature_compare
