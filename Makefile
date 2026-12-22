CXX ?= g++
CXXFLAGS ?= -std=c++14 -O2 -Wall -Wextra

huntech: $(wildcard src/*.cpp src/*.h)
	$(CXX) $(CXXFLAGS) -o $@ src/*.cpp

test: huntech
	./huntech < examples/demo.in | diff - examples/demo.out && echo "demo passed"

clean:
	rm -f huntech

.PHONY: test clean
