game: main.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o game main.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

board.o: board.cpp board.h space.h trap.h treasure.h player.h opponent.h
	g++ -O0 --coverage -c board.cpp

space.o: space.cpp space.h
	g++ -O0 --coverage -c space.cpp

trap.o: trap.cpp trap.h space.h
	g++ -O0 --coverage -c trap.cpp

helpers.o: helpers.cpp helpers.h space.h trap.h treasure.h player.h board.h opponent.h
	g++ -O0 --coverage -c helpers.cpp

treasure.o: treasure.cpp treasure.h space.h
	g++ -O0 --coverage -c treasure.cpp

player.o: player.cpp player.h space.h
	g++ -O0 --coverage -c player.cpp

opponent.o: opponent.cpp opponent.h space.h
	g++ -O0 --coverage -c opponent.cpp

test_space: test_space.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_space test_space.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_player: test_player.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_player test_player.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_opponent: test_opponent.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_opponent test_opponent.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_trap: test_trap.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_trap test_trap.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_treasure: test_treasure.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_treasure test_treasure.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_board: test_board.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o test_board test_board.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

integration_tests: integration_tests.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o
	g++ -O0 --coverage -o integration_tests integration_tests.cpp board.o space.o trap.o helpers.o treasure.o player.o opponent.o

test_main: test_main.cpp game
	g++ -o test_main test_main.cpp

test: game test_space test_player test_opponent test_trap test_treasure test_board integration_tests test_main
	./test_space
	./test_player
	./test_opponent
	./test_trap
	./test_treasure
	./test_board
	./integration_tests
	./test_main

coverage: test
	gcov -f -b -c board.cpp space.cpp trap.cpp helpers.cpp treasure.cpp player.cpp opponent.cpp > /dev/null
	gcov -f -b -c -o game-main.gcno main.cpp > /dev/null
	python3 coverage_check.py

clean:
	rm -f game test_space test_player test_opponent test_trap test_treasure test_board integration_tests test_main *.o *.gcda *.gcno *.gcov main_test_input.txt main_test_output.txt
