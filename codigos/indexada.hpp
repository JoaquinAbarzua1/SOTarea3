#ifndef INDEXADA_HPP
#define INDEXADA_HPP

#include "Disco.hpp"

bool asignar_indexada(Disco& disco, int tamanio_kb);
void liberar_indexada(Disco& disco, const Archivo& archivo);

#endif