
test: BloomFilter tests/BloomFilterTest.cpp
	g++ -std=c++11 -g -o test tests/BloomFilterTest.cpp BloomFilter.o
	./test
	rm -f *.o test
BloomFilter: src/BloomFilter.cpp
	g++ -std=c++11 -g -c -o BloomFilter.o src/BloomFilter.cpp
clean:
	rm -f *.o test