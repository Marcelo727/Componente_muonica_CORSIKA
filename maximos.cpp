#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <limits>

int main() {
    const std::string carpeta_entrada = "../muones_promedio_con_incerteza/";
    const std::string carpeta_salida  = "../maximos_muones_promedio/";
    const std::string archivo_salida  = carpeta_salida + "maximos_muones.txt";

    std::ofstream outfile(archivo_salida);
    if (!outfile.is_open()) {
        std::cerr << "No se pudo crear el archivo de salida.\n";
        return 1;
    }

    // Encabezado de la tabla
    outfile << "Archivo\t\t\tDepth_Mu+\tAvg_Mu+\tStd_Mu+\tDepth_Mu-\tAvg_Mu-\tStd_Mu-\n";

    for (int i = 1; i <= 3; ++i) { // CAMBIAR i HASTA NÚMERO DE CORRIDA DESEADA
        std::ostringstream input_name;
        input_name << "muones_promedio" << i << ".txt";

        std::ifstream infile(carpeta_entrada + input_name.str());
        if (!infile.is_open()) {
            std::cerr << "No se pudo abrir " << input_name.str() << std::endl;
            continue;
        }

        std::string line;
        std::getline(infile, line); // Saltar encabezado

        double max_mu_plus = -std::numeric_limits<double>::infinity();
        double max_mu_minus = -std::numeric_limits<double>::infinity();

        double depth_mu_plus = 0, std_mu_plus = 0;
        double depth_mu_minus = 0, std_mu_minus = 0;

        while (std::getline(infile, line)) {
            std::istringstream ss(line);
            double depth, avg_mup, std_mup, avg_mum, std_mum;
            ss >> depth >> avg_mup >> std_mup >> avg_mum >> std_mum;

            if (avg_mup > max_mu_plus) {
                max_mu_plus = avg_mup;
                depth_mu_plus = depth;
                std_mu_plus = std_mup;
            }

            if (avg_mum > max_mu_minus) {
                max_mu_minus = avg_mum;
                depth_mu_minus = depth;
                std_mu_minus = std_mum;
            }
        }

        infile.close();

        outfile << std::left << std::setw(24) << input_name.str()
                << std::fixed << std::setprecision(1) << depth_mu_plus << "\t"
                << std::setprecision(5) << max_mu_plus << "\t" << std_mu_plus << "\t"
                << depth_mu_minus << "\t" << max_mu_minus << "\t" << std_mu_minus << "\n";
    }

    outfile.close();
    std::cout << "Tabla de máximos guardada en '" << archivo_salida << "'.\n";
    return 0;
}
