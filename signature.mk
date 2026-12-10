# Separate signature-task build: make -f signature.mk
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

SIGNATURE_SRCS = signature_compare.cpp distance_penalty.cpp coordinates.cpp \
                 input.cpp knapsack.cpp greedy_sort.cpp greedy_heap.cpp
SIGNATURE_HDRS = distance_penalty.hpp coordinates.hpp input.hpp knapsack.hpp \
                 greedy_sort.hpp greedy_heap.hpp greedy_common.hpp

.DEFAULT_GOAL := signature_compare
signature_compare: $(SIGNATURE_SRCS) $(SIGNATURE_HDRS)
	$(CXX) $(CXXFLAGS) $(SIGNATURE_SRCS) -o $@

clean_signature:
	rm -f signature_compare

.PHONY: clean_signature
