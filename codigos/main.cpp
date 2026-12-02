#include <iostream>
#include "parseo.hpp"

using namespace std;

int main(int argc, char* argv[]){
     ConfigSimulacion config;

     if (!parseo_argumentos(argc, argv, config)){
          return 1;
     }

     return 0;
}