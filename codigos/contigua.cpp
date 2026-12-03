#include "contigua.hpp"
using namespace std;

int buscar_espacios_contiguos(const Disco& disco, int bloques_necesarios){
    int seguidos=0;
    int inicio=-1;

    // Recorro secuencialmente en busca de bloques contiguos donde quepen los bloques necesarios para guardar el archivo
    for (int i = 0; i< disco.total_bloques; i++) {
        if (bloque_libre(disco, i)) { // Si encuentro un bloque libre
            if (seguidos == 0) {
                inicio = i; // Comienzo a contar
            }

            seguidos++;

            if (seguidos == bloques_necesarios) { // First-Fit
                return inicio; // retorno posición del primer bloque
            }
        }

        else { // Si no está libre y aún no encuentro la cantidad de bloques contiguos esperada, reinicio los contadores
            seguidos = 0;
            inicio = -1;
        }
    }

    return -1; // No se encontraron los bloques suficientes
}

bool asignar_contigua(Disco& disco, int tamanio_kb) {
    int bloques_necesarios = calcular_bloques_necesarios(tamanio_kb, disco.config.tam_bloque_kb);

    int inicio = buscar_espacios_contiguos(disco, bloques_necesarios);
    if (inicio == -1) { // Si me retorna que no encontró los espacios necesarios
        return false; // No se pudo asignar
    }

    // Si no retornó false, se agrega el archivo nuevo y se le asignan sus datos
    Archivo nuevo;
    nuevo.id = disco.siguiente_id++;
    nuevo.tamanio_kb = tamanio_kb;
    nuevo.num_bloques_datos = bloques_necesarios;
    nuevo.bloque_inicio = inicio;
    nuevo.bloque_indice = -1; // No es un bloque índice, se deja en -1

    for (int i = 0; i < bloques_necesarios; i++) { // Ocupar bloques
        ocupar_bloque_datos(disco, inicio + i, nuevo.id);
    }

    disco.archivos.push_back(nuevo); // Se agrega al final del vector
    return true;
}

void liberar_contigua(Disco& disco, const Archivo& archivo) {
    for (int i = 0; i < archivo.num_bloques_datos; i++) { // Borrar solo los bloques que usa el archivo (bloques_necesarios)
        liberar_bloque(disco, archivo.bloque_inicio + i);
    }
}

bool acceder_contigua(const Disco& disco, const Archivo& archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos){
    // preventivo esto
    if(bloque_logico < 0 || bloque_logico >= archivo.num_bloques_datos){return false;}

    int pos = archivo.bloque_inicio + bloque_logico; // bloque_logico es el desplazamiento como tal

    //otra medida preventiva
    if (pos<0 || pos>= disco.total_bloques){return false;}

    bloque_fisico = pos;
    accesos_fisicos = 1; // es directo, no requiere de punteros ni tablas para leer
    return true;
}

