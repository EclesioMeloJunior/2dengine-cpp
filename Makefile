SDL_FLAGS=`sdl2-config --libs --cflags`
	
build:
	g++ -Wall -std=c++17 src/*.cpp $(SDL_FLAGS) -o engine;

run:
	./engine

clean:
	rm -rf ./engine
