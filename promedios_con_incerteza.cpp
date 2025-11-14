#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <vector>
#include <string>
#include <iomanip>
#include <cmath>

struct Stats {
    double sum_mup = 0.0;
    double sum_mum = 0.0;
    double sumsq_mup = 0.0;
    double sumsq_mum = 0.0;
    int count = 0;
};

int main() {
    const std::string carpeta_entrada = "../muones_filtrados/";
    const std::string carpeta_salida  = "../muones_promedio_con_incerteza/";

    for (int i = 1; i <= 3; ++i) { // CAMBIAR i HASTA NÚMERO DE CORRIDA DESEADA
        std::ostringstream input_name, output_name;
        input_name  << carpeta_entrada << "muones_filtrados" << i << ".txt";
        output_name << carpeta_salida  << "muones_promedio"  << i << ".txt";

        std::ifstream infile(input_name.str());
        std::ofstream outfile(output_name.str());

        if (!infile.is_open()) {
            std::cerr << "No se pudo abrir " << input_name.str() << std::endl;
            continue;
        }

        std::string line;
        std::getline(infile, line); // Saltar encabezado

        std::map<double, Stats> stats_by_depth;

        while (std::getline(infile, line)) {
            std::istringstream ss(line);
            int shower;
            double depth, mup, mum;
            ss >> shower >> depth >> mup >> mum;

            Stats& stats = stats_by_depth[depth];
            stats.sum_mup += mup;
            stats.sum_mum += mum;
            stats.sumsq_mup += mup * mup;
            stats.sumsq_mum += mum * mum;
            stats.count += 1;
        }

        // Escribir salida con desviación estándar muestral
        outfile << "Depth_g_cm2\tAvg_Mu+\tStd_Mu+\tAvg_Mu-\tStd_Mu-\n";
        for (const auto& [depth, stats] : stats_by_depth) {
            int N = stats.count;
            if (N < 2) continue;

            double avg_mup = stats.sum_mup / N;
            double avg_mum = stats.sum_mum / N;

            double std_mup = std::sqrt((stats.sumsq_mup - N * avg_mup * avg_mup) / (N - 1));
            double std_mum = std::sqrt((stats.sumsq_mum - N * avg_mum * avg_mum) / (N - 1));

            outfile << std::fixed << std::setprecision(1) << depth << "\t"
                    << std::setprecision(5) << avg_mup << "\t" << std_mup << "\t"
                    << avg_mum << "\t" << std_mum << "\n";
        }

        infile.close();
        outfile.close();
        std::cout << "Archivo " << output_name.str() << " generado con promedios e incertidumbres." << std::endl;
    }

    return 0;
}
