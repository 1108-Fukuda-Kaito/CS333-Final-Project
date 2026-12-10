#!/bin/bash

# Stop if any command fails
set -e

echo "Cleaning previous build files..."

rm -f game test_space test_player test_opponent
rm -f test_trap test_treasure test_board test_helpers
rm -f test_integration test_main
rm -f *.o *.gcda *.gcno *.gcov
rm -f main_test_input.txt main_test

echo "Compiling project files..."

g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c board.cpp -o board.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c helpers.cpp -o helpers.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c space.cpp -o space.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c trap.cpp -o trap.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c treasure.cpp -o treasure.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c player.cpp -o player.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -c opponent.cpp -o opponent.o

echo "Building game..."

g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o game main.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o

echo "Building unit tests..."

g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_space test_space.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_player test_player.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_opponent test_opponent.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_trap test_trap.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_treasure test_treasure.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_board test_board.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_helpers test_helpers.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o
g++ -std=c++11 -Wall -Wextra -g -O0 --coverage -o test_integration test_integration.cpp board.o helpers.o space.o trap.o treasure.o player.o opponent.o

echo "Building main smoke test..."

g++ -std=c++11 -Wall -Wextra -g -o test_main test_main.cpp

echo "Running tests..."

./test_space
./test_player
./test_opponent
./test_trap
./test_treasure
./test_board
./test_helpers
./test_integration
./test_main

echo "Generating coverage report..."

gcov -b -c board.cpp helpers.cpp space.cpp trap.cpp treasure.cpp player.cpp opponent.cpp >/dev/null
gcov -b -c -o game-main.gcno main.cpp >/dev/null

python3 coverage_check.py

echo "All tests and coverage checks completed!"
