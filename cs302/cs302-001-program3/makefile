# Compiler and compiler flags
CXX = g++
CXXFLAGS = -std=c++17 -g -Wall
# Source files, object files, and target executable
SRCS = Animals.cpp BST.cpp main.cpp
OBJS = $(SRCS:.cpp=.o)
EXECUTABLE = run
	
#making the executable
all: $(EXECUTABLE)
	
$(EXECUTABLE): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(EXECUTABLE)
	
%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INC_DIRS) -c $< -o $@
	
clean:
	rm -f $(OBJS) $(EXECUTABLE)
	
zip:
	zip Program3.zip $(SRCS) *.h Makefile readme.txt
