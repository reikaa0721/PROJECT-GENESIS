CXXFLAGS=-O3 -ffast-math -std=c++17 -Wall -I/tmp/cairo/usr/include
build/gen: genesis.cpp sea.h coast.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -l:libcairo.so.2 -o $@
