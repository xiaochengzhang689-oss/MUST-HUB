# MUST-HUB Makefile — consistently use g++ / C++17
CXX = g++
CXXFLAGS = -std=c++17 -Wall -Iinclude

SRC = src/main.cpp \
      src/member1.cpp \
      src/member2.cpp \
      src/member3.cpp \
      src/member4.cpp

TARGET = musthub

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

# Clean build artifacts (rm works under Windows MinGW; if rm is unavailable, use del /f instead)
clean:
	rm -f $(TARGET) $(TARGET).exe app.exe *.o
