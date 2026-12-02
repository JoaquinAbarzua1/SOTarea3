#ifndef DISCO_HPP
#define DISCO_HPP

#include <vector>
#include "parseo.hpp"

using namespace std;

#define LIBRE 0
#define DATOS 1
#define INDICE 2

#define ROJO "\x1b[31m"
#define VERD "\x1b[32m"
#define AMAR "\x1b[33m"
#define AZUL "\x1b[34m"
#define REST "\x1b[0m"


struct Bloque {
    int tipo; // libre 0, datos 1, indice 2
    int idArchivo; // vale -1 si no hay nadie (ta libre)
    int siguiente; // igualmente, vale -1 si no apunta a nadie (asignacion enlazada lo necesita)
    vector <int> indices; // si el tipo de bloque es tipo=2 entonces bloques de datos para indexado
};

// el archivo como tal y demas
struct Archivo {
    int id; // trivial
    int tamanio_kb; // no megas ni teras
    int num_bloques_datos;
    int bloque_inicio; // para contigua y enlazada
    int bloque_indice; // para indexada
};

// Ahora el disco (que incluye vector de archivos y bloques)
struct Disco {
    ConfigSimulacion config; 
    vector<Bloque> bloques; // aqui
    vector<Archivo> archivos; // aqui tambien
    int total_bloques; // autoexplicativo
    int bloques_libres; // autoexplicativo 
    int siguiente_id; // la idea es que cada archivo tenga un id unico, parte en 1 y sube siempre (1,2,3,....) no importa si se elimina un archivo
};

void iniciar_disco(Disco& disco, const ConfigSimulacion& config);
int calcular_bloques_necesarios(int tamanio_kb, int tam_bloque_kb);
bool bloque_libre(const Disco& disco, int pos);
bool ocupar_bloque_datos(Disco& disco, int pos, int id_archivo);
bool ocupar_bloque_indice(Disco& disco, int pos, int id_archivo, const vector<int>& lista_indices); 
void liberar_bloque(Disco&disco, int pos);
void imprimir_disco(const Disco& disco);

#endif