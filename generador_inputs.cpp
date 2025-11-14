#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

int main() {
    vector<string> energies = {
        "1.00E3", "1.67E3", "2.78E3", "4.64E3", "7.74E3",
        "1.29E4", "2.15E4", "3.59E4", "5.99E4", "1.00E5"
    };

    // Leer archivo base sim1.inp desde carpeta inp/
    ifstream base("../inp/sim1.inp");
    if (!base) {
        cerr << "No se pudo abrir ../inp/sim1.inp" << endl;
        return 1;
    }

    vector<string> lines;
    string line;
    while (getline(base, line)) {
        lines.push_back(line);
    }
    base.close();

    // Generar sim2.inp hasta sim10.inp en carpeta ../inp/
    for (int i = 0; i < 10; ++i) { // CAMBIAR i HASTA NÚMERO DE CORRIDA DESEADA
        vector<string> modified = lines;

        // Modificar RUNNR y ERANGE
        for (string& l : modified) {
            if (l.find("RUNNR") != string::npos) {
                stringstream ss;
                ss << "RUNNR   " << setw(2) << i+1 << "                              run number";
                l = ss.str();
            } else if (l.find("ERANGE") != string::npos) {
                l = "ERANGE  " + energies[i] + " " + energies[i] + "                     energy range of primary particle";
            }
        }

        // Guardar archivo en carpeta ../inp/
        string filename = "../inp/sim" + to_string(i+1) + ".inp";
        ofstream out(filename);
        if (!out) {
            cerr << "No se pudo crear " << filename << endl;
            continue;
        }
        for (const string& l : modified) {
            out << l << "\n";
        }
        out.close();
        cout << "Archivo generado: " << filename << endl;
    }

    return 0;
}

