#ifndef PARSEO_HPP
#define PARSEO_HPP

using namespace std;

#define CONTIGUA 1
#define ENLAZADA 2
#define INDEXADA 3

#define MAX_DISCO_MB 1000000
#define MAX_BLOQUES  1000000

struct ConfigSimulacion {
    int tam_disco_mb;
    int tam_bloque_kb;
    int disco_kb; //Tamaño del disco pero en KB para que sea divisible por el tamaño del bloque
    int sobrante_kb; //Los KB que no calzan con el tamaño del bloque, quedan descartados
    int total_bloques;
    int mecanismo; // 1 para contiguo, 2 para enlazado, 3 para indexado
    int min_archivo_kb; //Tamaño mínimo del disco
    int max_archivo_kb; // Tamaño máximo del disco
};

bool parseo_argumentos(int argc, char* argv[], ConfigSimulacion& config);

#endif