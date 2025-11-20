CFLAGS = -std=c++17 -g -ggdb
LDFLAGS = -lglfw -lvulkan -ldl -lpthread -lX11 -lXxf86vm -lXrandr -lXi

ClubEngine: src/*.cpp src/*.hpp
	g++ $(CFLAGS) -o ClubEngine src/*.cpp $(LDFLAGS)

.PHONY: test clean

test: ClubEngine
	./ClubEngine
clean:
	rm -f ClubEngine