CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -Iinclude
SRC_DIR = src
OBJ_DIR = build

# List of source files
SRCS = $(SRC_DIR)/main.cpp $(SRC_DIR)/scheduler.cpp
OBJS = $(OBJ_DIR)/main.o $(OBJ_DIR)/scheduler.o $(OBJ_DIR)/context.o

# Main target
threads: $(OBJS)
	$(CXX) $(CXXFLAGS) -o threads $(OBJS)

# Compile C++ files
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Compile Assembly
$(OBJ_DIR)/context.o: $(SRC_DIR)/context.S | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Create build dir if not exists
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

clean:
	rm -rf $(OBJ_DIR) threads