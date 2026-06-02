tester: vector.c tester.c
	clang vector.c tester.c -o tester

valgrind: tester
	valgrind --leak-check=full ./tester
