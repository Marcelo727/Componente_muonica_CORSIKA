#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <regex>
#include <iomanip>

int main() {
    const std::string carpeta_long = "../long/";
    const std::string carpeta_salida = "../muones_filtrados/";

    for (int i = 1; i <= 3; ++i) { // Iterar sobre las 10 corridas
        std::ostringstream inName, outName;

        // Corrección aquí: nombre como DAT00001.long, DAT00010.long, etc.
        inName << carpeta_long << "DAT" << std::setfill('0') << std::setw(6) << i << ".long";
        outName << carpeta_salida << "muones_filtrados" << i << ".txt";

        std::ifstream infile(inName.str());
        std::ofstream outfile(outName.str());

        if (!infile.is_open()) {
            std::cerr << "No se pudo abrir " << inName.str() << std::endl;
            continue;
        }

        outfile << "Shower\tDepth_g_cm2\tMu+\tMu-\n";

        std::string line;
        bool in_section = false;
        int shower = 0;

        while (std::getline(infile, line)) {
            if (line.find("LONGITUDINAL DISTRIBUTION") != std::string::npos) {
                std::smatch match;
                std::regex shower_regex("SHOWER\\s+(\\d+)");
                if (std::regex_search(line, match, shower_regex)) {
                    shower = std::stoi(match[1]);
                    in_section = true;
                }
                continue;
            }

            if (in_section && line.find("DEPTH") != std::string::npos) {
                continue;
            }

            if (in_section && std::regex_match(line, std::regex("^\\s*\\d.*"))) {
                std::istringstream ss(line);
                double depth, dummy;
                double mu_plus = 0.0, mu_minus = 0.0;

                ss >> depth;
                for (int col = 2; col <= 6; ++col) {
                    if (col == 5)
                        ss >> mu_plus;
                    else if (col == 6)
                        ss >> mu_minus;
                    else
                        ss >> dummy;
                }

                outfile << shower << '\t'
                        << std::fixed << std::setprecision(1) << depth << '\t'
                        << mu_plus << '\t' << mu_minus << '\n';
                continue;
            }

            if (in_section && !std::regex_match(line, std::regex("^\\s*\\d.*")) &&
                line.find("DEPTH") == std::string::npos) {
                in_section = false;
            }
        }

        infile.close();
        outfile.close();
        std::cout << "Archivo " << outName.str() << " generado correctamente." << std::endl;
    }

    return 0;
}
