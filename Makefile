CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -pedantic
LDLIBS = -lcryptopp

OBJECTS = src/user_interface.o src/data_reader.o src/authenticator.o src/communicator.o src/data_writer.o
TEST_OBJECTS = $(patsubst %.cpp,%.o,$(wildcard tests/*.cpp))

vclient: src/main.o $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS)

unit_tests: $(TEST_OBJECTS) $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@ $(LDLIBS) -lUnitTest++

src/%.o: src/%.cpp src/*.h
	$(CXX) $(CXXFLAGS) -c $< -o $@

tests/%.o: tests/%.cpp src/*.h
	$(CXX) $(CXXFLAGS) -Isrc -c $< -o $@

test: unit_tests
	./unit_tests

acceptance: vclient
	./acceptance/acceptance.sh

doc:
	doxygen Doxyfile
	$(MAKE) -C doc/latex
	cp doc/latex/refman.pdf doc/vclient_reference.pdf

clean:
	rm -rf vclient unit_tests src/*.o tests/*.o doc acceptance.log

.PHONY: test acceptance doc clean
