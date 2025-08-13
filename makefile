CXX = g++

SOURCES = main.cpp MainWindow.cpp serial.cpp
OBJECTS = $(SOURCES:.cpp=.o)
EXECUTABLE = arayuz_app.exe

CXXFLAGS = -std=c++17 -g -Wall `pkg-config --cflags gtkmm-4.0`
LDFLAGS = `pkg-config --libs gtkmm-4.0`

all: $(EXECUTABLE)

$(EXECUTABLE): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(EXECUTABLE) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(EXECUTABLE)

.PHONY: all clean