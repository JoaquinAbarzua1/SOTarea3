#include "parseo.hpp"
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

bool parsear_entero_positivo(const string& entrada, int& t_d) { // Para asegurase que ingresen números enteros positivos
    stringstream ss(entrada);
    char letra;

    if (!(ss >> t_d) || (ss >> letra) || t_d <= 0) { // ss >> devuelve true si puede leer el dato (no quiero que hayan char en los argumentos recibidos, sólo enteros positivos)
        return false;
    }

    return true;
}

void imprimir_uso(const char* nombre_programa) {
    cout << "Formato esperado: " << nombre_programa << " <disco_MB> <bloque_KB> <mecanismo> <min_archivo_KB> <max_archivo_KB>\n";

    cout << "para mecanismo: 1 = Contigua, 2 = Enlazada, 3 = Indexada\n";
}

bool parseo_argumentos(int argc, char* argv[], ConfigSimulacion& config) {

    if (argc != 6) {
        cout << "ERROR: Numero incorrecto de argumentos (se esperan 5).\n";
        imprimir_uso(argv[0]);
        return false;
    }

    if (!parsear_entero_positivo(argv[1], config.tam_disco_mb)) {
        cout << "ERROR: <disco_MB> debe ser un entero positivo valido.\n";
        imprimir_uso(argv[0]);
        return false;
    }

    if (!parsear_entero_positivo(argv[2], config.tam_bloque_kb)) {
        cout << "ERROR: <bloque_KB> debe ser un entero positivo valido.\n";
        imprimir_uso(argv[0]);
        return false;
    }

    if (!parsear_entero_positivo(argv[3], config.mecanismo) ||
        config.mecanismo < 1 || config.mecanismo > 3) {
        cout << "ERROR: <mecanismo> debe ser 1 (Contigua), 2 (Enlazada) o 3 (Indexada).\n";
        imprimir_uso(argv[0]);
        return false;
    }

    if (!parsear_entero_positivo(argv[4], config.min_archivo_kb)) {
        cout << "ERROR: <min_archivo_KB> debe ser un entero positivo valido.\n";
        imprimir_uso(argv[0]);
        return false;
    }

    if (!parsear_entero_positivo(argv[5], config.max_archivo_kb)) {
        cout << "ERROR: <max_archivo_KB> debe ser un entero positivo valido.\n";
        imprimir_uso(argv[0]);
        return false;
    }

    // Limitar disco_MB para que disco_kb (y sumas en KB) quepan siempre en 'int' sin overflow
    if (config.tam_disco_mb > MAX_DISCO_MB) {
        cout << "ERROR: <disco_MB> excede el maximo permitido (" << MAX_DISCO_MB << " MB).\n";
        return false;
    }
    config.disco_kb = config.tam_disco_mb * 1024;

    // Al menos debe caber 1 bloque en el disco
    if (config.tam_bloque_kb > config.disco_kb) {
        cout << "ERROR: <bloque_KB> (" << config.tam_bloque_kb
             << " KB) no puede ser mayor que el disco (" << config.disco_kb << " KB).\n";
        return false;
    }

    // Calcular bloques completos y KB sobrantes
    config.total_bloques = config.disco_kb / config.tam_bloque_kb;
    config.sobrante_kb = config.disco_kb % config.tam_bloque_kb;

    if (config.total_bloques > MAX_BLOQUES) {
        cout << "ERROR: La cantidad de bloques (" << config.total_bloques
             << ") excede el maximo permitido en memoria (" << MAX_BLOQUES << ").\n";
        return false;
    }

    // Caso borde de Indexada: 1 bloque indice + minimo 1 bloque de datos = 2 bloques
    if (config.mecanismo == INDEXADA && config.total_bloques < 2) {
        cout << "ERROR: Asignacion indexada requiere al menos 2 bloques (1 indice + 1 datos).\n";
        return false;
    }

    // Permitir min <= max (no estricto, permite probar archivos de tamaño fijo)
    if (config.min_archivo_kb > config.max_archivo_kb) {
        cout << "ERROR: <min_archivo_KB> no puede ser mayor que <max_archivo_KB>.\n";
        return false;
    }

    // El archivo maximo no puede superar la capacidad realmente usable en bloques
    int capacidad_usable_kb = config.total_bloques * config.tam_bloque_kb;
    if (config.max_archivo_kb > capacidad_usable_kb) {
        cout << "ERROR: <max_archivo_KB> (" << config.max_archivo_kb << " KB) supera la capacidad usable del disco (" << capacidad_usable_kb << " KB).\n";
        return false;
    }

    // Si el disco no era multiplo exacto del bloque, avisar sin abortar
    if (config.sobrante_kb > 0) {
        cout << "AVISO: El disco (" << config.disco_kb << " KB) no es divisible exacto por " << config.tam_bloque_kb << " KB. Se descartan " << config.sobrante_kb << " KB sobrantes (bloques usables: " << config.total_bloques << ").\n";
    }

    cout << "Parametros de configuracion:\n";
    cout << "DISCO: " << config.tam_disco_mb << " MB (" << config.disco_kb << " KB)\n";
    cout << "BLOQUE: " << config.tam_bloque_kb << " KB (" << config.total_bloques << " bloques usables)\n";
    cout << "MECANISMO: ";
    if (config.mecanismo == CONTIGUA) cout << "Contigua (First-Fit)\n";
    else if (config.mecanismo == ENLAZADA) cout << "Enlazada\n";
    else cout << "Indexada\n";
    cout << "ARCHIVOS: " << config.min_archivo_kb << " KB - " << config.max_archivo_kb << " KB\n";

    return true;
}