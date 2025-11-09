CXX = g++
CXXFLAGS = -Iinclude -std=c++17

SRC = src/main.cpp src/system_info.cpp src/process_info.cpp src/utils.cpp
OBJ = $(SRC:.cpp=.o)
TARGET = system_monitor

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
