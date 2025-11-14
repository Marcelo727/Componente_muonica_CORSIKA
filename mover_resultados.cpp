#include <iostream>
#include <cstdlib>
#include <string>

int main() {
    const std::string run_path = "../../";         // ubicación actual de los archivos generados
    const std::string carpeta_long  = "../long/";
    const std::string carpeta_dat   = "../dat/";
    const std::string carpeta_log   = "../log/";

    // Mover archivos .long
    std::string mover_long = "mv " + run_path + "DAT*.long " + carpeta_long;
    std::cout << "Moviendo archivos .long a " << carpeta_long << std::endl;
    system(mover_long.c_str());

    // Mover binarios DAT* (excepto .long)
    std::string mover_binarios = "find " + run_path +
        " -maxdepth 1 -type f -name 'DAT*' ! -name '*.long' -exec mv {} " + carpeta_dat + " \\;";
    std::cout << "Moviendo archivos binarios DAT* a " << carpeta_dat << std::endl;
    system(mover_binarios.c_str());

    // Mover archivos test* (logs)
    std::string mover_logs = "mv " + run_path + "test* " + carpeta_log;
    std::cout << "Moviendo archivos test* a " << carpeta_log << std::endl;
    system(mover_logs.c_str());

    std::cout << "Todos los archivos fueron organizados correctamente.\n";
    return 0;
}

