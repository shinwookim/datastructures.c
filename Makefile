
test: DiGraph tests/test_DiGraph.cpp
	g++ -std=c++11 -g -o test tests/test_DiGraph.cpp DiGraph.o
	./test
DiGraph: src/DiGraph.cpp
	g++ -std=c++11 -g -c -o DiGraph.o src/DiGraph.cpp
clean:
	rm -f *.o test