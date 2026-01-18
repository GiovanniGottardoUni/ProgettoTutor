#include <iostream>
#include <stdexcept>
#include "Highway.h"
#include "Simulator.h"

int main() {
    try {
        std::cout << "Avvio Simulatore Tutor Autostradale" << std::endl;

        // Lettura di Highway.txt, ordinamento dei nodi, assegnazione ID e validazione
        std::cout << "Caricamento Highway.txt..." << std::endl;
        Highway highway("Data/Highway.txt");

        std::cout << "Mappa caricata: " << highway.getExitCount() << " svincoli e "
                  << highway.getGateCount() << " varchi trovati." << std::endl;

        // Inizializzazione del Simulatore
        std::cout << "Inizio simulazione..." << std::endl;
        Simulator sim;

        // Generazione di 10.000 veicoli e scrittura dei file Runs.txt e Passages.txt
        std::cout << "Generazione di " << sim.getNumVehicles() << " veicoli in corso..." << std::endl;
        sim.runSimulation(highway);

        std::cout << "\nSimulazione completata con successo!" << std::endl;
        std::cout << "I file sono stati generati nella cartella Data/" << std::endl;

    } catch (const std::runtime_error& e) {
        std::cerr << "\nERRORE CRITICO: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "\nERRORE GENERICO: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
