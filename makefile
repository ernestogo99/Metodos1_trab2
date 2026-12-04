CXX ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
TARGET := trab2_metodos1.exe
RUN := .\$(TARGET)
CLEAN := if exist $(TARGET) del /Q $(TARGET)
else
TARGET := trab2_metodos1
RUN := ./$(TARGET)
CLEAN := rm -f $(TARGET)
endif

SOURCES := $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)

INCLUDES := -Iinclude \
	-Iinclude/application \
	-Iinclude/factory \
	-Iinclude/matrices \
	-Iinclude/methods \
	-Iinclude/results \
	-Iinclude/services \
	-Iinclude/views

HEADERS := $(wildcard include/*.h include/*/*.h include/*/*/*.h)

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(INCLUDES) $(SOURCES) -o $@

run: $(TARGET)
	$(RUN)

test: run

clean:
	$(CLEAN)
