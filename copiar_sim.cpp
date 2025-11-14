#include <iostream>
#include <cstdlib>
#include <string>

int main() {
    const std::string carpeta_inp = "../inp/";
    const std::string carpeta_run = "../../"; // carpeta 'run/' desde scripts/

    for (int i = 1; i <= 3; ++i) { // CAMBIAR i HASTA NÚMERO DE CORRIDA DESEADA
        std::string archivo = "sim" + std::to_string(i) + ".inp";
        std::string origen = carpeta_inp + archivo;
        std::string destino = carpeta_run + archivo;

        std::string comando = "cp " + origen + " " + destino;
        std::cout << "Copiando: " << comando << std::endl;
        int status = system(comando.c_str());

        if (status != 0) {
            std::cerr << "Error al copiar " << archivo << std::endl;
        }
    }

    std::cout << "Todos los archivos fueron copiados a la carpeta 'run/'.\n";
    return 0;
}
