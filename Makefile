CXX 	 = g++
CXXFLAGS = -std=c++11 -Wall -Werror
TARGET	 = sighting_search

$(TARGET): sighting_search.cc
	$(CXX) $(CXXFLAGS) sighting_search.cc -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.dat
