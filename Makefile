all:
	 g++ -std=c++17 -Wall -Wextra -pthread codigos/main.cpp codigos/parseo.cpp codigos/Disco.cpp codigos/contigua.cpp codigos/enlazada.cpp codigos/indexada.cpp  -o fs
	 @echo "\n\n./fs <disco_MB> <bloque_KB> <mecanismo> <min_archivo_KB> <max_archivo_KB>"
clean:
	rm -f fs