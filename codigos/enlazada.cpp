#include "enlazada.hpp"
using namespace std;

bool asignar_enlazada (Disco& disco, int tamanio_kb){
    // primero, se saca la cuenta de la cantidad de bloques a utilizar
     int bloques_necesarios = calcular_bloques_necesarios(tamanio_kb, disco.config.tam_bloque_kb);

     // por si las moscas
     if (bloques_necesarios <= 0){return false;}

     // si la cantidad de bloques disponibles es menor a la cantidad que pedi, no puedo exigir nada
     if(disco.bloques_libres < bloques_necesarios){return false;}

     // bakan, hay mas o misma cantidad de bloques libres que los que pedi. Pero quiero saber a que bloques me voy a asignar
     vector<int> elegidos;
    
     // recorrer el disco
     int pendientes=bloques_necesarios; 
     for(int i=0; i<disco.total_bloques && pendientes>0 ; i++){
        if(bloque_libre(disco, i)){
            elegidos.push_back(i); // el bloque esta libre, por ende la posicion i se guarda en el vector de posiciones
            pendientes--; // si llega a cero se detiene pq no podemos sobrepasar la cantidad de bloques pedida
        }
     }

     int usados = elegidos.size(); // para no tener el error al comparar valores
     if (usados<bloques_necesarios){return false;}

     Archivo nuevo;
     nuevo.id=disco.siguiente_id++; // se incrementa el contado para el proximo archivo que se cree
     nuevo.tamanio_kb=tamanio_kb;
     nuevo.num_bloques_datos=bloques_necesarios;
     nuevo.bloque_inicio = elegidos[0]; // desde posicion cero en el vector
     nuevo.bloque_indice =-1; // no hay bloque indice, ese es pal tipo 2

     for (int i=0; i< bloques_necesarios; i++){
        int pos_actual = elegidos[i];
        ocupar_bloque_datos(disco, pos_actual, nuevo.id);

        if(i+1 < bloques_necesarios) // si es el ultimo bloque, no pueo apuntar al proximo bloque, pero mientras no sea el ultimo (sea true) apunto al siguiente
        {
            disco.bloques[pos_actual].siguiente = elegidos [i+1]; // bloque actual apunta al prox
        } else{
            disco.bloques[pos_actual].siguiente = -1; // el ultimo bloque tiene valor puntero igual a NULO
        }
     }
     disco.archivos.push_back(nuevo); // archivo adoptado (lo registra en disco)
     return true;
}

void liberar_enlazada(Disco& disco, const Archivo& archivo){
    // voy a liberar bloques pq soy bacan, pero necesito saber quienes son los bloques a eliminar. Bueno, como en enlazada desde el bloque 1 se sabe los demas (conoce a un tipo que conoce a otro tipo que conoce a otro tipo). QUEDA
    int actual = archivo.bloque_inicio; // el q empieza todo (su posicion)

    // mientras el actual no sea un NADIE, el siguiente bucle libera los bloques hasta vaciar todo.
    while(actual!=-1) {
        int sig=disco.bloques[actual].siguiente; // al que está apuntando nuestro bloque actual
        liberar_bloque(disco, actual);
        actual=sig; // de adelante pa atras (inicio a final)
    }
}


//si quiero el bloque fisico correspondiente al bloque logico en asignacion enlazada, tendre que recorrer de forma secuencial
// entonces en el peor de los casos se tiene O(n) de complejidad
bool acceder_enlazada (const Disco& disco, const Archivo& archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos){
    // preventivo (que el desplazamiento sea legal)
    if(bloque_logico <0 || bloque_logico >= archivo.num_bloques_datos){return false;}

    int actual= archivo.bloque_inicio; 
    int accesos=0; 

    // al ser esto enlazado, no se puede ir directo al bloque solicitado, sino que hay que recorrer bloque por bloque (0 a bloque_logico).
    for(int paso=0; paso <= bloque_logico; paso++)
    {
        // verificar para actual (tiene q apuntar a una dirección valida) 
        if(actual < 0 || actual >= disco.total_bloques){return false;}
    
    accesos++; // cada paso implica leer un bloque del disco
        
    // en el caso en que se llegue a destino () -> termina ejecucion en tru
    if(paso == bloque_logico){
        bloque_fisico=actual; // pues no hay siguiente, se llega al bloque pedido
        accesos_fisicos=accesos; // complejidad O(n), acceso aleatorio es secuencial (peor que en la contigua que es directa)
        return true;}

        // actualizar (se da un paso al siguiente bloque)
        actual= disco.bloques[actual].siguiente;
    }
    return false;
}

