all: demo test_runner

SortedList.o: SortedList.cpp SortedList.h
	g++ -std=c++17 -Wall -c SortedList.cpp -o SortedList.o

demo: demo.cpp SortedList.o
	g++ -std=c++17 -Wall demo.cpp SortedList.o -o demo

run_demo: demo
	./demo

test_runner: test.cpp SortedList.o
	g++ -std=c++17 -Wall test.cpp SortedList.o -o test_runner

run_test: test_runner
	./test_runner

clean:
	rm -f *.o demo test_runner log.txt

rebuild: clean all
