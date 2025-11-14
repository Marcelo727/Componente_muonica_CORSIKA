#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <regex>

double extraer_energia_desde_sim(const std::string& sim_filename) {
    std::ifstream sim(sim_filename);
    if (!sim.is_open()) {
        std::cerr << "No se pudo abrir " << sim_filename << std::endl;
        return -1;
    }

    std::string line;
    std::regex erange_regex(R"(ERANGE\s+([0-9.Ee+-]+))");

    while (std::getline(sim, line)) {
        std::smatch match;
        if (std::regex_search(line, match, erange_regex)) {
            return std::stod(match[1]);
        }
    }

    return -1;
}

int main() {
    const std::string carpeta_inp = "../inp/";
    const std::string carpeta_maximos = "../maximos_muones_promedio/";
    const std::string archivo_entrada = carpeta_maximos + "maximos_muones.txt";
    const std::string archivo_salida  = carpeta_maximos + "maximos_muones_con_energia.txt";

    std::ifstream infile(archivo_entrada);
    std::ofstream outfile(archivo_salida);

    if (!infile.is_open() || !outfile.is_open()) {
        std::cerr << "Error al abrir los archivos de entrada o salida.\n";
        return 1;
    }

    std::string header;
    std::getline(infile, header);
    outfile << header << "\tEnergia_GeV\n";

    std::string line;
    int count = 0;
    while (std::getline(infile, line) && count < 3) {  // CAMBIAR COUNT HASTA NÚMERO DE CORRIDA DESEADA
        std::istringstream ss(line);
        std::string archivo;
        ss >> archivo;

        std::regex index_regex(R"(\D+(\d+)\.txt)");
        std::smatch match;
        if (std::regex_search(archivo, match, index_regex)) {
            int idx = std::stoi(match[1]);
            std::ostringstream simfile;
            simfile << carpeta_inp << "sim" << idx << ".inp";

            double energia = extraer_energia_desde_sim(simfile.str());
            outfile << line << "\t" << std::fixed << std::setprecision(1) << energia << "\n";
        } else {
            outfile << line << "\t?\n";
        }

        count++;
    }

    infile.close();
    outfile.close();

    std::cout << "Archivo generado: " << archivo_salida << std::endl;
    return 0;
}
