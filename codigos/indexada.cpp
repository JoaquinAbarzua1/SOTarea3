#include "indexada.hpp"

using namespace std;

bool asignar_indexada(Disco& disco, int tamanio_kb) {
    int bloques_datos = calcular_bloques_necesarios(tamanio_kb, disco.config.tam_bloque_kb);
    int total_necesarios = bloques_datos + 1; // 1 bloque para indexado

    if (disco.bloques_libres < total_necesarios) { // Si no quedan bloques suficientes
        return false;
    }

    // No retornó false anteriormente así que alcanzan los bloques
    int pos_indice = -1;
    vector<int> bloques_datos_pos;

    for (int i = 0; i < disco.total_bloques; i++) { // Recorro el disco hasta encontrar el primer bloque vacío
        if (bloque_libre(disco, i)) { // Si no se ha asignado el bloque índice, aquí se asigna
            if (pos_indice == -1) {
                pos_indice = i;
            }

            else { // Si el bloque índice ya fue asignado, empiezo a guardar las posiciones donde se asignarán los bloques de archivo
                bloques_datos_pos.push_back(i); // Se guarda la posición del bloque usado en el vector
                if ((int)bloques_datos_pos.size() == bloques_datos) { // El vector tiene el mismo tamaño que la cantidad de posiciones guardadas para asignar bloques para el archivo
                    break;
                }
            }
        }
    }

    if (pos_indice == -1 || (int)bloques_datos_pos.size() < bloques_datos) { // Si no se pudo asignar un bloque para los índices o si no se pudieron guardar todas las posiciones para los bloques de datos necesarios, retorna falso (no se pudo guardar archivo)
        return false;
    }

    Archivo nuevo;
    nuevo.id = disco.siguiente_id++;
    nuevo.tamanio_kb = tamanio_kb;
    nuevo.num_bloques_datos = bloques_datos;
    nuevo.bloque_inicio = -1; // No se usa asignación contigua
    nuevo.bloque_indice = pos_indice;

    ocupar_bloque_indice(disco, pos_indice, nuevo.id, bloques_datos_pos);

    for (int i = 0; i < bloques_datos; i++) {
        ocupar_bloque_datos(disco, bloques_datos_pos[i], nuevo.id);
    }

    disco.archivos.push_back(nuevo);
    return true;
}

void liberar_indexada(Disco& disco, const Archivo& archivo) {
    int pos_indice = archivo.bloque_indice;
    if (pos_indice < 0 || pos_indice >= disco.total_bloques) { // Si se busca fuera del rango válido 
        return;
    }

    vector<int> lista = disco.bloques[pos_indice].indices;

    for (int i = 0; i < (int)lista.size(); i++) { // Se loberan los bloques de datos
        liberar_bloque(disco, lista[i]);
    }

    liberar_bloque(disco, pos_indice); // Luego el bloue de índices
}
bool acceder_indexada(const Disco& disco, const Archivo& archivo, 
    int bloque_logico, int& bloque_fisico, int& accesos_fisicos){
        // similar a las implementaciones anteriores (bloque pedido debe estar si o si en el rango valido, o no pasa na)
        if(bloque_logico<0 || bloque_logico>= archivo.num_bloques_datos){return false;}

        int pos_indice = archivo.bloque_indice; // recordar que en asignacion indexada bloque indice representa
        // la direccion fisica del bloque que contiene la tabla de punteros.

        // verificar posicion legal
        if(pos_indice < 0 || pos_indice >= disco.total_bloques){return false;}

        // bueno, se procede a leer la TABLA DE INDICES
        const vector<int>& tabla = disco.bloques[pos_indice].indices;
        int total_indices=tabla.size(); // no quiero atao con el entero sin signo ni nada por el estilo.

        if(bloque_logico >= total_indices){return false;} // primer acceso a disco (cuando lee el bloque de indices)
        
        int pos_datos = tabla[bloque_logico];
        if (pos_datos < 0 || pos_datos >= disco.total_bloques) {return false;}

        bloque_fisico = pos_datos;
        accesos_fisicos = 2;
        return true;
    }

