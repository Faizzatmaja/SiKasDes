# Compiler and flags
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
TARGET = program
OBJDIR = obj

# Source and object files
SOURCES = main.cpp transaksi.cpp desa.cpp menu.cpp utils.cpp akun.cpp
OBJECTS = $(OBJDIR)/main.o $(OBJDIR)/transaksi.o $(OBJDIR)/desa.o $(OBJDIR)/menu.o $(OBJDIR)/utils.o $(OBJDIR)/akun.o

# Default target
all: directories $(TARGET)

# Create object directory if it doesn't exist
directories:
	@mkdir -p $(OBJDIR)

# Link all object files into the final executable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

# Compile main.cpp
$(OBJDIR)/main.o: main.cpp transaksi.h desa.h menu.h utils.h akun.h structures.h
	$(CXX) $(CXXFLAGS) -c main.cpp -o $(OBJDIR)/main.o

# Compile transaksi.cpp
$(OBJDIR)/transaksi.o: transaksi.cpp transaksi.h structures.h
	$(CXX) $(CXXFLAGS) -c transaksi.cpp -o $(OBJDIR)/transaksi.o

# Compile desa.cpp
$(OBJDIR)/desa.o: desa.cpp desa.h structures.h
	$(CXX) $(CXXFLAGS) -c desa.cpp -o $(OBJDIR)/desa.o

# Compile menu.cpp
$(OBJDIR)/menu.o: menu.cpp menu.h desa.h transaksi.h utils.h akun.h structures.h
	$(CXX) $(CXXFLAGS) -c menu.cpp -o $(OBJDIR)/menu.o

# Compile utils.cpp
$(OBJDIR)/utils.o: utils.cpp utils.h
	$(CXX) $(CXXFLAGS) -c utils.cpp -o $(OBJDIR)/utils.o

# Compile akun.cpp
$(OBJDIR)/akun.o: akun.cpp akun.h structures.h
	$(CXX) $(CXXFLAGS) -c akun.cpp -o $(OBJDIR)/akun.o

# Clean compiled files
clean:
	rm -rf $(OBJDIR) $(TARGET)

# Rebuild from scratch
rebuild: clean all

# Run program
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean rebuild run directories
