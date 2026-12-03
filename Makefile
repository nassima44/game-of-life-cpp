# Jeu de la vie - compilation
#   make         compile le programme
#   make test    compile puis lance les tests unitaires
#   make clean   supprime les fichiers compilés

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
LDLIBS   = -lsfml-graphics -lsfml-window -lsfml-system

TARGET = gameoflife
SRCS   = $(shell find src tests -name '*.cpp')
OBJS   = $(SRCS:%.cpp=build/%.o)
DEPS   = $(OBJS:.o=.d)

all: $(TARGET)

# Édition de liens : les bibliothèques SFML sont placées APRÈS les fichiers objets.
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(LDFLAGS) $(OBJS) -o $@ $(LDLIBS)

# Compilation de chaque .cpp en .o (dans build/).
# -MMD -MP : recompile automatiquement un .cpp quand un .hpp qu'il inclut change.
build/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -Isrc -Itests -MMD -MP -c $< -o $@

test: $(TARGET)
	./$(TARGET) --test

clean:
	rm -rf build $(TARGET)

-include $(DEPS)

.PHONY: all test clean
