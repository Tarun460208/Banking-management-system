# ============================================================
#  Project  : Banking Management System
#  Author   : Tarun Gaurav
#  Date     : 17/05/2026
#  Makefile : Builds the Banking Management System project
# ============================================================

CXX     = g++                        # C++ compiler
CXXFLAGS = -Wall -Wextra -std=c++17  # Compiler flags: all warnings + C++17 standard
TARGET  = banking                    # Output executable name
SRCS    = main.cpp banking.cpp       # Source files to compile
OBJS    = $(SRCS:.cpp=.o)            # Auto-generate object file names from source list

# Default target: build the executable
all: $(TARGET)

# Link all object files into the final executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)
	@echo "Build successful! Run with: ./banking"

# Compile each .cpp file into a .o object file
%.o: %.cpp banking.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Remove all build artifacts
clean:
	rm -f $(OBJS) $(TARGET) accounts.dat temp.dat
	@echo "Cleaned all build artifacts."

# Declare non-file targets
.PHONY: all clean
