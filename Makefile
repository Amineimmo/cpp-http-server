# Variables
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++20 -MMD -MP
DEPS = $(OBJS:.o=.d)

-include $(DEPS)
TARGET = serverlauncher
SRCS = src/main.cpp src/server.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)


%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)