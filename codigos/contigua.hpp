#ifndef CONTIGUA_HPP
#define CONTIGUA_HPP

#include "Disco.hpp"

int buscar_espacios_contiguos(const Disco& disco, int bloques_necesarios);
bool asignar_contigua(Disco& disco, int tamanio_kb);
void liberar_contigua(Disco& disco, const Archivo& archivo);
bool acceder_contigua(const Disco& disco, const Archivo& archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos);

#endif