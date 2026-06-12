CXX = g++
CXXFLAGS = -Wall -O2
LIBS = -lGL -lGLU -lglut -lm
TARGET = solar_system
SRCS = main.cpp scene.cpp animation.cpp hud.cpp input.cpp clipping.cpp quiz.cpp
OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)
$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET) $(LIBS)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
clean:
	rm -f $(OBJS) $(TARGET)
