FLAGS = -Wall -Wextra -Werror -pedantic
.PHONY: test clean traffic
test: traffic
	./traffic
traffic:
	$(CXX) -std=c++11 $(FLAGS) tests/traffic.cpp -o traffic
clean:
	rm -f traffic
