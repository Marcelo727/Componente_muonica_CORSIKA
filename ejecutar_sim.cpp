#include <iostream>
#include <cstdlib>
#include <string>

int main() {
    const std::string corsika_dir = "../../";
    const std::string corsika_exec = "./corsika77550Linux_EPOS_urqmd";

    for (int i = 1; i <= 3; ++i) { // CAMBIAR i HASTA NÚMERO DE CORRIDA DESEADA
        std::string nombre_inp = "sim" + std::to_string(i) + ".inp";
        std::string logname = "test" + std::to_string(i) + ".log";

        // Comando: ejecuta corsika y guarda salida en run/testX.log
        std::string comando = "bash -c 'cd " + corsika_dir +
                              " && " + corsika_exec + " < " + nombre_inp + " > " + logname + " 2>&1'";

        std::cout << "Ejecutando sim" << i << ".inp ..." << std::endl;

        int status = system(comando.c_str());

        if (status != 0) {
            std::cerr << "Error al ejecutar " << nombre_inp << " (código: " << status << ")\n";
        } else {
            std::cout << "Simulación " << nombre_inp << " finalizada.\n";
        }
    }

    std::cout << "Todas las simulaciones han terminado.\n";
    return 0;
}
