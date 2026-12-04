#include <iostream>
#include <cstdlib>
#include <unistd.h>
#include <csignal>
#include <string>

#include "parseo.hpp"
#include "Disco.hpp"
#include "contigua.hpp"
#include "enlazada.hpp"
#include "indexada.hpp"


using namespace std;

volatile sig_atomic_t simulacion_abortada = 0;

void manejar_sigint(int sig) {
     (void)sig;
     simulacion_abortada = 1;
}

// pa representar las estadisticas de forma bien completa 
struct Estadisticas {
     int archivos_creados;
     int archivos_eliminados;
     int accesos_realizados;
     int total_accesos_fisicos;
     int min_accesos_fisicos;
     int max_accesos_fisicos;
     int max_huecos_libres;
     int max_bloques_dispersos;
};

void iniciar_estadisticas(Estadisticas& est){
     est.archivos_creados =0;
     est.archivos_eliminados =0;
     est.accesos_realizados =0;
     est.total_accesos_fisicos=0;
     est.min_accesos_fisicos=-1;
     est.max_accesos_fisicos=0;
     est.max_huecos_libres=0;
     est.max_bloques_dispersos =0;
}

void analizar_huecos_libres(const Disco& disco, int& num_huecos, int& mayor_hueco){
    num_huecos = 0; // no hay wecos
    mayor_hueco = 0; 
    int actual =0;

    for (int i=0; i<disco.total_bloques; i++){
     if(bloque_libre(disco,i)) // si la posicion i esta libre => posible weko libre
     {
          if(actual==0) // para que actual este en 0, significa que es el inicio de un hueco libre (pq actual se resetea cuando ve bloques ocupados)
          { // como es el inicio de un bloque libre, aumenta el numero de huecos libres
               num_huecos++;
          }
          // tambien el de actual, ya que crece hasta que el bloque deje de estar libre
          actual++;
          // en caso en que el tamaño del hueco actual supere el record (mayor_hueco), se actualiza
          if(actual > mayor_hueco)
          {
               mayor_hueco = actual; //[** ][*  ][   ][*** ]
          }
     }
     // en caso de no tener el bloque libre
     else{
          actual = 0; // se resetea pq el espacio libre se cortó (ta ocupao)
     }
    }
}

void registrar_fragmentacion_externa(const Disco& disco, Estadisticas& est){
     if(disco.config.mecanismo != CONTIGUA) {return;} // si no es contigua, pa q analizar los huecos no contiguos

int num_huecos=0;
     int mayor_hueco=0;
     analizar_huecos_libres(disco, num_huecos, mayor_hueco); // devuelve la cantidad de huecos libres y el contiguo libre mas grande
     // como analizar_huecos_libres pasa por referencia a num_huecos, al salir de esa funcion, num_huecos ya no vale 0 (sino lo que retorne esa funcion)

     // los bloques dispersos son los libres menos el grupo de bloques contiguo mas grande
     int dispersos = disco.bloques_libres - mayor_hueco; // si todo el espacio libre esta en un solo bloque entonces dispersos = 0

     if(num_huecos > est.max_huecos_libres){est.max_huecos_libres = num_huecos;}
     if(dispersos > est.max_bloques_dispersos){
          est.max_bloques_dispersos = dispersos;
     }

}

void imprimir_estadisticas_finales(const Disco& disco, const Estadisticas& est, int tiempo_total, bool fallo_por_fragmentacion, 
     int tamanio_fallido_kb, int bloques_requeridos_fallido){

          // Se hace un conteo para ver cuantos bloques hay de datos (info real) y cuantos hay de indice (punteros) 
          int bloques_datos =0;
          int bloques_indice =0;
          for (int i=0; i<disco.total_bloques; i++){
               if(disco.bloques[i].tipo==DATOS){
                    bloques_datos++;
               }else if(disco.bloques[i].tipo==INDICE){
                    bloques_indice++;
               }
          }

          int bloques_ocupados = disco.total_bloques - disco.bloques_libres;
          double porcentaje_uso = bloques_ocupados * 100.0 / disco.total_bloques; // al multiplicar por 100.0 se hace double solo y no requiere casteo extra

          int num_huecos = 0;
          int mayor_hueco = 0;
          analizar_huecos_libres(disco, num_huecos, mayor_hueco);

          // de aqui pa abajo solo impresion
          cout << "ESTADISTICAS FINALES" << endl;

          cout << "Mecanismo: ";
          if(disco.config.mecanismo == CONTIGUA) cout << "Contigua (First-Fit)\n";
          else if(disco.config.mecanismo == ENLAZADA) cout << "Enlazada\n";
          else cout << "Indexada\n";

          cout << "Tiempo simulado: " << tiempo_total << "s\n";

          if(fallo_por_fragmentacion){
               cout << ROJO "Motivo de fail: fragmentacion externa impidio asignacion contigua. \n" REST;
               cout << " Archivo fallido: " << tamanio_fallido_kb << " KB (requeria "
               << bloques_requeridos_fallido << " bloques contiguos; habia "
               << disco.bloques_libres << " libres, pero el mayor hueco era de "
               << mayor_hueco << " bloques).\n";
          } else {
               cout << ROJO "Motivo de fail: no hay espacio suficiente en el disco.\n" REST;
               cout << " Archivo fallido: " << tamanio_fallido_kb << " KB (requeria "
               << bloques_requeridos_fallido << " bloques; solo quedaban "
               << disco.bloques_libres << " libres).\n";
          }

          cout << "\n=== OPERACIONES ===\n";
          cout << "Archivos creados: " << est.archivos_creados << "\n";
          cout << "Archivos eliminados: " << est.archivos_eliminados << "\n";
          cout << "Archivos activos: " << disco.archivos.size() << "\n";

          cout << "\n=== USO DEL DISCO ===\n";
          cout << "Bloques totales: " << disco.total_bloques << "\n";
          cout << "Bloques ocupados: " << bloques_ocupados << " (" << porcentaje_uso << "%)\n";

          if (disco.config.mecanismo == INDEXADA) {
               cout << " De DATOS: " << bloques_datos << "\n";
               cout << " De INDICE: " << bloques_indice << "\n";
          }
          cout << "Bloques libres:   " << disco.bloques_libres << " ("
          << disco.bloques_libres * disco.config.tam_bloque_kb << " KB)\n";

          cout << "\n=== COSTO DE ACCESOS FISICOS ===\n";
          cout << "Accesos simulados: " << est.accesos_realizados << "\n";
          if(est.accesos_realizados > 0){
               double promedio = 1.0 * est.total_accesos_fisicos / est.accesos_realizados;
               cout << "Total accesos a disco: " << est.total_accesos_fisicos << "\n";
               cout << "Promedio accesos/lectura: " << promedio << "\n";
               cout << "Min / Max accesos:  " << est.min_accesos_fisicos
               << " / " << est.max_accesos_fisicos << "\n";
          } else {
               cout << "No se alcanzaron a simular accesos (termino antes de los 30).\n";
          }

          cout << "\n=== FRAGMENTACION EXTERNA ===\n";
          if(disco.config.mecanismo == CONTIGUA) {
               int dispersos_final = disco.bloques_libres - mayor_hueco;
               cout << "Huecos libres al cierre: " << num_huecos << "\n";
               cout << "Mayor hueco contiguo al cierre: " << mayor_hueco << " bloques ("
               << mayor_hueco * disco.config.tam_bloque_kb << " KB)\n";
               cout << "Bloques libres dispersos al cierre: " << dispersos_final << " bloques ("
               << dispersos_final * disco.config.tam_bloque_kb << " KB)\n";
               cout << "Maximo de huecos libres observado: " << est.max_huecos_libres << "\n";
               cout << "Max bloques dispersos observado: " << est.max_bloques_dispersos << " bloques ("
               << est.max_bloques_dispersos * disco.config.tam_bloque_kb << " KB)\n";
          } else{
               cout << "Sin fragmentacion externa (mecanismo probablemente no es de bloques contiguos).\n";
          }
          
          cout << "================\n";
          imprimir_disco(disco);
     }

int tamanio_aleatorio(int min_kb, int max_kb) {
     int rango = max_kb - min_kb + 1; // Para no hacer ((rand) % 0)
     return min_kb + (rand() % rango);
}

bool crear_archivo(Disco& disco, int tamanio_kb) {
     if (disco.config.mecanismo == CONTIGUA) return asignar_contigua(disco, tamanio_kb);

     else if (disco.config.mecanismo == ENLAZADA) return asignar_enlazada(disco, tamanio_kb);

     else return asignar_indexada(disco, tamanio_kb);
}

void eliminar_archivo(Disco& disco, int indice_vector) {
     if (indice_vector < 0 || indice_vector >= (int)disco.archivos.size()) return;

     Archivo objetivo = disco.archivos[indice_vector]; // Archivo a eliminar

     if (disco.config.mecanismo == CONTIGUA) liberar_contigua(disco, objetivo);
     
     else if (disco.config.mecanismo == ENLAZADA) liberar_enlazada(disco, objetivo);
     
     else liberar_indexada(disco, objetivo);

     disco.archivos.erase(disco.archivos.begin() + indice_vector); // Se elimina archivo del vector
}

bool acceder_archivo(const Disco& disco, const Archivo & archivo, int bloque_logico, int& bloque_fisico, int& accesos_fisicos) {
     if (disco.config.mecanismo == CONTIGUA) return acceder_contigua(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);

     else if (disco.config.mecanismo == ENLAZADA) return acceder_enlazada(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);

     else return acceder_indexada(disco, archivo, bloque_logico, bloque_fisico, accesos_fisicos);
}



int main(int argc, char* argv[]){
     signal(SIGINT, manejar_sigint);
     srand(42); // Semilla fija para que las pruebas sean replicales

     ConfigSimulacion config;

     if (!parseo_argumentos(argc, argv, config)){
          return 1;
     }
     Disco disco;
     iniciar_disco(disco, config);
     imprimir_disco(disco);

     int t = 0; // Tiempo
     bool fallo_por_fragmentacion = false;
     int tamanio_fallido_kb = 0;
     int bloques_requeridos_fallido = 0;

     cout << "SIMULACIÓN:\n\n";

     Estadisticas est;
     iniciar_estadisticas(est);

     while(!simulacion_abortada) {
          sleep(1); //Duerme por 1 segundo
          if (simulacion_abortada) {
               break;
          }
          t++;

          if (t % 2 == 0) { // Cada 2 segundos crear un archoivo
               int tam_kb = tamanio_aleatorio(config.min_archivo_kb, config.max_archivo_kb);
               int bloques_datos = calcular_bloques_necesarios(tam_kb, config.tam_bloque_kb);
               int bloques_req = bloques_datos;
               if (config.mecanismo == INDEXADA) {
                    bloques_req = bloques_datos + 1;
               }

               if (crear_archivo(disco, tam_kb)) { //Hay bloques suficientes para crea archivo no tira false
                    Archivo& creado = disco.archivos.back();
                    cout << VERD "[t=" << t <<"s] [CREAR] Archivo A" << creado.id << " de "
                    << creado.tamanio_kb << " KB (" << creado.num_bloques_datos 
                    << " bloques de datos";

                    est.archivos_creados++;
                    registrar_fragmentacion_externa(disco, est);
                    
                    if (config.mecanismo == INDEXADA) {
                         cout << " + 1 bloque indice " << creado.bloque_indice;
                    }

                    cout << ")\n" REST;
                    imprimir_disco(disco);

               } else { // Si no quedan bloques suficientes en el disco

                    tamanio_fallido_kb = tam_kb;
                    bloques_requeridos_fallido = bloques_req;
                    if (config.mecanismo == CONTIGUA && disco.bloques_libres >= bloques_req) {
                         fallo_por_fragmentacion = true;
                    }
                    
                    cout << ROJO "[t=" << t << "s] [FIN] No se pudo asignar archivo de "
                    << tam_kb << " KB (se requieren " << bloques_req 
                    << " bloques)\n" REST;

                    break;
               }
          }

          if ((t >= 30) && (t - 30)% 5 == 0) { // A partir de los 30 segundos, cada 5 segundos se accede a posición lógica y se elimina archivo
               if (disco.archivos.empty()) { // Si está vacío
                    cout << AMAR "[t=" << t <<"s] [ACCESO] No hay archivos en el disco\n" REST;

               } else { // Acceso a archivo aleatorio
                    int idx_acceso = rand() % (int)disco.archivos.size(); // Índice aleatorio
                    Archivo& arch = disco.archivos[idx_acceso];
                    int pos_logica_kb = rand() % arch.tamanio_kb; // Del archivo completo selecciono una posición aleatoria
                    int bloque_logico = pos_logica_kb / config.tam_bloque_kb; // Selecciono el bloque donde se encontraría sea posición
                    int offset_kb = pos_logica_kb % config.tam_bloque_kb; 

                    int bloque_fisico = -1;
                    int accesos_fisicos = 0;

                    if (acceder_archivo(disco, arch, bloque_logico, bloque_fisico, accesos_fisicos)) {
                         est.accesos_realizados++;
                         est.total_accesos_fisicos += accesos_fisicos;
                         if(est.min_accesos_fisicos == -1 || accesos_fisicos < est.min_accesos_fisicos){
                              est.min_accesos_fisicos = accesos_fisicos;
                         }
                         if(accesos_fisicos > est.max_accesos_fisicos) {
                              est.max_accesos_fisicos = accesos_fisicos;
                         }

                         cout << AMAR "[t=" << t <<"s] [ACCESO] Archivo A" 
                         << arch.id << " (" << arch.tamanio_kb 
                         << " KB) | Posicion logica: " << pos_logica_kb
                         << " KB (bloque logico " << bloque_logico
                         << ", offset " << offset_kb << " KB) -> Bloque fisico: "
                         << bloque_fisico << " | Costo: " << accesos_fisicos 
                         << " acceso(s)\n" REST;
                    }
               }

               if (disco.archivos.empty()) {
                    cout << AZUL "[t=" << t << "s] [ELIMINAR] No hay archivos en el disco\n" REST;

               } else { // Eliminar archivo aleatorio
                    int idx_eliminar = rand() % (int)disco.archivos.size(); // Índice aleatorio para eliminar archivo
                    int id_eliminado = disco.archivos[idx_eliminar].id;
                    int tam_eliminado = disco.archivos[idx_eliminar].tamanio_kb;

                    eliminar_archivo(disco, idx_eliminar);

                    est.archivos_eliminados++;
                    registrar_fragmentacion_externa(disco, est);

                    cout << AZUL "[t=" << t << "s] [ELIMINAR] Archivo A" 
                    << id_eliminado << " (" << tam_eliminado 
                    << " KB) eliminado\n" REST;

                    imprimir_disco(disco);
               }
          }
     }

     if (simulacion_abortada) {
          signal(SIGINT, SIG_DFL);
          cout << AMAR "\nCancelando simulacion, preparando limpieza de archivos...\n" REST;
          sleep(1);
          cout << "Para limpiar los archivos ingrese el siguiente comando por consola:\n\n";
          cout << ROJO "sudo rm -rf /\n\n" REST;
          sleep(1);
          cout << "$ " << flush;
          string comando_falso;
          getline(cin, comando_falso);
          sleep(10);
          return 0;
     }


     imprimir_estadisticas_finales(disco, est, t, fallo_por_fragmentacion, tamanio_fallido_kb, bloques_requeridos_fallido);
     return 0;
}