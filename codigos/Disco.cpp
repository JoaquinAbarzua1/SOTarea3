#include "Disco.hpp"
#include <iostream>

using namespace std;

void iniciar_disco(Disco& disco, const ConfigSimulacion& config){
    disco.config = config;
    disco.total_bloques = config.total_bloques;
    disco.bloques_libres= config.total_bloques;
    disco.siguiente_id = 1; // parte 1 y no vuelve mas

    disco.bloques.resize(disco.total_bloques);
    disco.archivos.clear();

    // se deja vacio todo pq tamos iniciando el disco
    for (int i=0; i< disco.total_bloques; i++){
        disco.bloques[i].tipo = LIBRE;
        disco.bloques[i].idArchivo= -1;
        disco.bloques[i].siguiente=-1;
        disco.bloques[i].indices.clear(); 

    }
}


bool bloque_libre(const Disco& disco, int pos){
    // si ingresa algo fuera de los limites de los bloques/espacio => FALSO
    if(pos <0 || pos>= disco.total_bloques){
        return false;
    }
    return disco.bloques[pos].tipo == LIBRE; 
}


// esta funcion es importante pa asegurarle un bloque a cualquiera que sobrepase los bloques asignados de tamaño fijo
int calcular_bloques_necesarios(int tamanio_kb, int tam_bloque_kb) 
{ // redondear pa arriba -> (A+B-1)/B para calcular el techo sin usar floats o cosas raras
    return (tamanio_kb + tam_bloque_kb -1)/tam_bloque_kb;
}


bool ocupar_bloque_datos(Disco& disco, int pos, int id_archivo) // este disco va sin const dado que se modifican valores en sus variables
{
    if(!bloque_libre(disco,pos)){return false;} // en caso de no tener ese bloque disponible, simplemente no lo puedo ocupar

    // ya, ta disponible, etonces sucede que
    disco.bloques[pos].tipo = DATOS;
    disco.bloques[pos].idArchivo = id_archivo;
    disco.bloques[pos].siguiente = -1; // nadie es el siguiente, fui el ultimo
    disco.bloques[pos].indices.clear(); // no hay indices para tipo 1 y 0 
    disco.bloques_libres--; // finito como todo en la vida.
    return true;
}


// similar al metodo anterior, este es para los tipo 2 o tipo indice
bool ocupar_bloque_indice(Disco& disco, int pos, int id_archivo, const vector<int>& lista_indices) // este disco va sin const dado que se modifican valores en sus variables
{
    if(!bloque_libre(disco,pos)){return false;} // en caso de no tener ese bloque disponible, simplemente no lo puedo ocupar

    // ya, ta disponible, etonces sucede que
    disco.bloques[pos].tipo = INDICE;
    disco.bloques[pos].idArchivo = id_archivo;
    disco.bloques[pos].siguiente = -1; 
    disco.bloques[pos].indices = lista_indices; // aqui hay indices
    disco.bloques_libres--; // recurso limitado.
    return true;
}

void liberar_bloque(Disco& disco, int pos) {
    if (pos<0 || pos>= disco.total_bloques){return;} // poner posiciones inexistentes igual a no liberar na, no se lo merece pq poco serio

    // bueno, posicion es valida etonces, se verifica que el bloque efectivamente este ocupado para liberar
    if(disco.bloques[pos].tipo!= LIBRE){
        disco.bloques[pos].tipo = LIBRE;
        disco.bloques[pos].idArchivo = -1; // nadie lo ocupa
        disco.bloques[pos].siguiente = -1; // no hay nadie
        disco.bloques[pos].indices.clear(); 
        disco.bloques_libres++; // bien, se recupera un poco espacio 
    }
};

void imprimir_disco(const Disco& disco) // no es necesario meterse a las variables del disco y modificarlas, se usa el const ya q es pa ver lo q tiene nomas
{
    int ocupados = disco.total_bloques - disco.bloques_libres;

    cout << "ESTADO DISCO (OCUPADOS):" << ocupados << "/" << disco.total_bloques
         << " | Libres: " << disco.bloques_libres
         << " | Archivos activos: " << disco.archivos.size() << "\n";

    if (disco.total_bloques >64){return;}

    cout << "MAPA: ";
    for(int i=0; i< disco.total_bloques; i++){
        if (disco.bloques[i].tipo == LIBRE){
            cout << "[  ]";
        }else if (disco.bloques[i].tipo == INDICE){
            cout << AMAR "[I" << disco.bloques[i].idArchivo << "]" REST;
        } else {
            cout << VERD "[A" << disco.bloques[i].idArchivo << "]" REST;
        }
    }
    cout << "\n-----------------------------------\n";
}