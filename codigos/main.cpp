#include <iostream>
#include "parseo.hpp"
#include "Disco.hpp"

using namespace std;



int main(int argc, char* argv[]){
     ConfigSimulacion config;

     if (!parseo_argumentos(argc, argv, config)){
          return 1;
     }
     Disco disco;
     iniciar_disco(disco, config);
     imprimir_disco(disco);
     return 0;
}