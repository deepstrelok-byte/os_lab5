CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17
INCLUDE = -Iinclude

all: lib1/libimpl1.so lib2/libimpl2.so program1/program1 program2/program2

lib1/libimpl1.so: lib1/implementation.cpp include/contracts.h
	$(CXX) $(CXXFLAGS) $(INCLUDE) -fPIC -shared $< -o $@

lib2/libimpl2.so: lib2/implementation.cpp include/contracts.h
	$(CXX) $(CXXFLAGS) $(INCLUDE) -fPIC -shared $< -o $@

program1/program1: program1/main.cpp lib1/libimpl1.so
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -L./lib1 -limpl1 \
	-Wl,-rpath,'$$ORIGIN/../lib1' -o $@

program2/program2: program2/main.cpp include/contracts.h
	$(CXX) $(CXXFLAGS) $(INCLUDE) $< -ldl -o $@

clean:
	rm -f lib1/libimpl1.so lib2/libimpl2.so
	rm -f program1/program1 program2/program2

.PHONY: all clean