CXX = g++
CXXFLAGS = -std=c++17 -O2

all: test

test: Exercice11.cpp
	$(CXX) $(CXXFLAGS) -o tests_ex11 Exercice11.cpp
	.\tests_ex11 > output.log
	@echo "Tests terminés. Résultats : results.csv et results.md"
