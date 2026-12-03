#ifndef ENLAZADA_HPP
#define ENLAZADA_HPP
using namespace std;

#include "Disco.hpp"

bool asignar_enlazada (Disco& disco, int tamanio_kb);
void liberar_enlazada (Disco& disco, const Archivo& archivo);
bool acceder_enlazada (const Disco& disco, const Archivo& archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos);

#endif