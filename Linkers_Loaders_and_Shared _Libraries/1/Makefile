CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++20

TARGET = app

OBJS = main.o

LIBS = -L. -lA -lB -lMath

$(TARGET): $(OBJS) libMath.a 
	$(CXX) $(OBJS) $(LIBS) -o $(TARGET)

main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c main.cpp -o main.o

Calculator.o: Calculator.cpp
	$(CXX) $(CXXFLAGS) -c Calculator.cpp -o Calculator.o

libMath.a: Calculator.o
	ar rcs libMath.a Calculator.o

clean: 
	rm -f *.o *.a $(TARGET)