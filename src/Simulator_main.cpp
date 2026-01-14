#include <iostream>
#include <stdexcept>
#include "Highway.h"
#include "Simulator.h"

int main() {
    try {
        std::cout << "=== Avvio Simulatore Tutor Autostradale ===" << std::endl;

        // 1. Caricamento dell'autostrada
        // Il costruttore di Autostrada esegue internamente:
        // - Lettura di Highway.txt
        // - Ordinamento dei nodi
        // - Assegnazione ID e Validazione dei vincoli (min 2 varchi, etc.)
        std::cout << "[1/3] Caricamento Highway.txt..." << std::endl;
        Autostrada highway("Data/Highway.txt");

        std::cout << "      Mappa caricata: " << highway.getNumeroSvincoli() << " svincoli e " 
                  << highway.getNumeroVarchi() << " varchi trovati." << std::endl;

        // 2. Inizializzazione del Simulatore
        std::cout << "[2/3] Inizializzazione motore di simulazione..." << std::endl;
        Simulatore sim;

        // 3. Esecuzione della simulazione
        // Genererà 10.000 veicoli e scriverà Runs.txt e Passages.txt
        std::cout << "[3/3] Generazione di 10.000 veicoli in corso..." << std::endl;
        sim.eseguiSimulazione(highway);

        std::cout << "\nSimulazione completata con successo!" << std::endl;
        std::cout << "File generati nella cartella Data/:" << std::endl;
        std::cout << "- Runs.txt (Dettagli percorsi)" << std::endl;
        std::cout << "- Passages.txt (Dati varchi per il Tutor)" << std::endl;

        std::cout << "\nSTAMPA AUTOSTRADA" << std::endl;

        highway.stampaMappa();


    } catch (const std::runtime_error& e) {
        // Cattura errori di file mancanti o validazione autostrada fallita
        std::cerr << "\nERRORE CRITICO: " << e.what() << std::endl;
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "\nERRORE GENERICO: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}