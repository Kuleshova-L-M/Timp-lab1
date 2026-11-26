CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I..
LDLIBS = -lUnitTest++

TARGET = run_tests
SRCS = main.cpp ../modAlphaCipher.cpp

all: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LDLIBS)

clean:
	rm -f $(TARGET)

.PHONY: all clean
