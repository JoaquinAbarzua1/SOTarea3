#ifndef ARCHIVO_H
#define ARCHIVO_H
using namespace std;
#include <vector>

struct Archivo {
    int id; 
    long long tamanioBytes;
    vector<int> bloquesDatos;
    int bloqueIndice; // lo requiere asignacion indexada para saber la ubicacion del bloque indice

    Archivo(int identificador, long long tamanio) {
        id = identificador;
        tamanioBytes = tamanio;
        bloqueIndice = -1;
    }
};

#endif