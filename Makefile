# make        : compile le programme
# make test   : compile puis lance les tests
# make clean  : supprime le programme compilé

CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LIBS = -lsfml-graphics -lsfml-window -lsfml-system

gameoflife: src/*.cpp src/*.hpp
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) src/*.cpp -o gameoflife $(LDFLAGS) $(LIBS)

test: gameoflife
	./gameoflife --test

clean:
	rm -f gameoflife
