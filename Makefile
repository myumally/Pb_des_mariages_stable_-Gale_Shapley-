CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

# Télécharger Catch2 si nécessaire
CATCH2_URL = https://github.com/catchorg/Catch2/releases/download/v3.5.0/catch.hpp
CATCH2_FILE = catch.hpp

# Cible par défaut
all: test

# Télécharger Catch2
$(CATCH2_FILE):
	@echo "Téléchargement de Catch2..."
	@curl -L $(CATCH2_URL) -o $(CATCH2_FILE) || wget $(CATCH2_URL) -O $(CATCH2_FILE)

# Compiler les tests
test: test.cpp pb_mariages_stables.hpp $(CATCH2_FILE)
	$(CXX) $(CXXFLAGS) test.cpp -o test
	@echo "Compilation réussie. Exécutez './test' pour lancer les tests."

# Compiler le programme principal
main: main.cpp pb_mariages_stables.hpp
	$(CXX) $(CXXFLAGS) main.cpp -o main

# Exécuter les tests
run-test: test
	./test

# Nettoyer les fichiers générés
clean:
	rm -f test main *.o

# Nettoyer aussi Catch2
clean-all: clean
	rm -f $(CATCH2_FILE)

.PHONY: all test main run-test clean clean-all

