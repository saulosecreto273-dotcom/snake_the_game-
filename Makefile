CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra
LDFLAGS  ?= -pthread
DEPFLAGS  = -MMD -MP

BUILD_DIR = build
# test.cpp tem um main isolado e não faz parte do executável do jogo.
SOURCES   = $(filter-out test.cpp,$(wildcard *.cpp))
OBJECTS   = $(patsubst %.cpp,$(BUILD_DIR)/%.o,$(SOURCES))
DEPS      = $(OBJECTS:.o=.d)

.PHONY: all snake run clean

# Sem main.cpp, 'make' compila os módulos para arquivos objeto. Quando ele
# existir, 'make' também gera o executável.
ifeq ($(wildcard main.cpp),)
all: $(OBJECTS)
else
all: snake
endif

# Quando main.cpp existir, esta regra gera o executável do jogo.
snake: $(OBJECTS)
	$(CXX) $(OBJECTS) $(LDFLAGS) -o $@

run: snake
	./snake

$(BUILD_DIR)/%.o: %.cpp | $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR) snake

-include $(DEPS)
