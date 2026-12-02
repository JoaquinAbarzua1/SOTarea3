all:
	 g++ -std=c++17 -Wall -Wextra -pthread codigos/main.cpp codigos/parseo.cpp codigos/Disco.cpp -o fs

clean:
	rm -f fs