CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -pedantic
TARGET = wifi_simulator
SOURCES = main.cpp

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET)

test: $(TARGET)
	./$(TARGET)