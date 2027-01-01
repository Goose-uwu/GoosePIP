CXX = g++
CXXFLAGS = -Wall -Wextra -Wpedantic -std=c++17 
PIP_SRC_DIR = lvgl-preview/src

test: tests/pip_test
	./tests/pip_test

tests/pip_test: tests/pip_test.cpp $(PIP_SRC_DIR)/pip.cpp $(PIP_SRC_DIR)/pip.hpp
	$(CXX) $(CXXFLAGS) -UNDEBUG -I$(PIP_SRC_DIR) tests/pip_test.cpp $(PIP_SRC_DIR)/pip.cpp -o $@

clean:
	rm -f tests/pip_test

rebuild:
	$(MAKE) -B test

.PHONY: clean rebuild test
