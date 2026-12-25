CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra

OBJS = main.o vec2.o metrics.o transform.o box.o report.o

all: demo

demo: $(OBJS)
	$(CXX) $(OBJS) -o demo

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) demo
