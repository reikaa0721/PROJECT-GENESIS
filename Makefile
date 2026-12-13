CXXFLAGS=-O3 -ffast-math -std=c++17 -Wall $(CPPFLAGS)
build/gen: genesis.cpp sea.h coast.h
	mkdir -p build
	$(CXX) $(CXXFLAGS) $< -l:libcairo.so.2 -o $@
