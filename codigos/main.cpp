#include <iostream>
#include <cstdlib>
#include <unistd.h>

#include "parseo.hpp"
#include "Disco.hpp"
#include "contigua.hpp"
#include "enlazada.hpp"
#include "indexada.hpp"


using namespace std;

int tamanio_aleatorio(int min_kb, max_kb) {
     int rango = max_kb - min_kb + 1; // Para no hacer ((rand) % 0)
     return min_kb + (rand() % rango);
}

bool crear_archivo(Disco& disco, int tamanio_kb) {
     if (disco.config.mecanismo == CONTIGUA) return asignar_contigua(disco, tamanio_kb);

     else if (disco.config.mecanismo == ENLAZADA) return asignar_enlazada(disco. tamanio_kb);

     else return asignar_indexada(disco, tamanio_kb);
}

void eliminar_archivo(Disco& disco, int indice_vector) {
     if (indice_vector < 0 || indice_vector >= (int)discos.archivos.size()) return;

     Archivo objetivo = disco.archivo[indice_vector]; // Archivo a eliminar

     if (disco.config.mecanismo == CONTIGUA) liberar_contigua(disco, objetivo);
     
     else if (disco.config.mecanimo == ENLAZADA) liberar_enlazada(disco, objetivo) liberar_indexada(disco, objetivo);

     disco.archivos.erase(disco.archivos.begin() + indice_vector); // Se elimina archivo del vector
}

bool acceder_archivo(const Disco& disco, const Archivo & archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos) {
     if (disci.config.mecanismo == CONTIGUA) return acceder_contigua(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);

     else if (disco.config.mecanismo == ENLAZADA) return acceder_enlazada(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);

     else return acceder_indexada(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);
}



int main(int argc, char* argv[]){

     srand(42); // Semilla fija para que las pruebas sean replicales

     ConfigSimulacion config;

     if (!parseo_argumentos(argc, argv, config)){
          return 1;
     }
     Disco disco;
     iniciar_disco(disco, config);
     imprimir_disco(disco);

     int t == 0; // Tiempo
     bool fallo_por_fragmentación = false;
     int tamanio_fallido_kb = 0;
     int bloques_requeridos, falliddo = 0;

     cout << "Iniciando simulación de los discos";

     whie(true) {
          sleep(1); //Duerme por 1 segundo
          t++;

          if (t % 2 == 0) { // Cada 2 segundos crear un archoivo
               int tam_kb = tamanio_aleatorio(config.min_archivo, config.max_archivo_kb);
               int bloques_datos = calcular.bloques.necesarios(tam_kb, cofig.tam_bloque_kb);
               int bloques_req = bloques_datos;
               if (config.mecanismo == INDEXADA) {
                    bloques_req = bloques_datos + 1;
               }

               if (crear_archivo(disco.archivos.back()))


          }

     }

     return 0;
}