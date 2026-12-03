all:
	 g++ -std=c++17 -Wall -Wextra -pthread codigos/main.cpp codigos/parseo.cpp codigos/Disco.cpp codigos/contigua.cpp codigos/enlazada.cpp codigos/indexada.cpp  -o fs

clean:
	rm -f fs