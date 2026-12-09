
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

OBJS = main.o input.o greedy_sort.o greedy_heap.o knapsack.o

p3: $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o p3

main.o: main.cpp input.hpp knapsack.hpp greedy_sort.hpp greedy_heap.hpp 
	$(CXX) $(CXXFLAGS) -c main.cpp

input.o: input.cpp input.hpp knapsack.hpp
	$(CXX) $(CXXFLAGS) -c input.cpp

greedy_sort.o: greedy_sort.cpp greedy_sort.hpp greedy_common.hpp knapsack.hpp
	$(CXX) $(CXXFLAGS) -c greedy_sort.cpp

greedy_heap.o: greedy_heap.cpp greedy_heap.hpp greedy_common.hpp knapsack.hpp
	$(CXX) $(CXXFLAGS) -c greedy_heap.cpp

knapsack.o: knapsack.cpp knapsack.hpp
	$(CXX) $(CXXFLAGS) -c knapsack.cpp

clean:
	rm -f *.o p3
