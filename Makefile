CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Wpedantic
SOURCES = Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp
OBJETS = $(SOURCES:.cpp=.o)
CIBLE = gestion_parc
EXECUTABLE = ./$(CIBLE)

ifeq ($(OS),Windows_NT)
    CIBLE := $(CIBLE).exe
    EXECUTABLE = .\$(CIBLE)
    LDFLAGS += -static
    SHELL := cmd.exe
    .SHELLFLAGS := /C
    RM = del /Q
endif

.PHONY: all test demo clean
all: $(CIBLE)

$(CIBLE): $(OBJETS)
	$(CXX) $(LDFLAGS) $^ -o $@

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

test: $(CIBLE)
	$(EXECUTABLE) --tests

demo: $(CIBLE)
	$(EXECUTABLE) --demo

clean:
	$(RM) $(CIBLE) $(OBJETS) $(OBJETS:.o=.d)

-include $(OBJETS:.o=.d)
