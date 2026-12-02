
test: DiGraph.o DeadlockDetector.o tests/test.cpp
	g++ -std=c++11 -g -o test tests/test.cpp DiGraph.o DeadlockDetector.o
	./test

DeadlockDetector.o: src/DeadlockDetector.cpp
	g++ -std=c++11 -g -c -o DeadlockDetector.o src/DeadlockDetector.cpp

DiGraph.o: src/DiGraph.cpp
	g++ -std=c++11 -g -c -o DiGraph.o src/DiGraph.cpp
clean:
	rm -f *.o test