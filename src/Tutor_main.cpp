#include <iostream>
#include <string>
#include <stdexcept>
#include "Highway.h"
#include "Tutor.h"

int main() {
    try {
        std::cout << "Sistema Tutor Autostradale" << std::endl;

        //Caricamento Configurazione Autostrada
        // Si aspetta Data/Highway.txt come da specifiche
        Highway highway("Data/Highway.txt");
        std::cout << "Mappa autostradale caricata" << std::endl;

        //Inizializzazione Tutor
        Tutor tutor(highway);
        
        //Caricamento Dati Simulazione da Passages.txt
        std::cout << "Caricamento dati di traffico da Data/Passages.txt" << std::endl;
        tutor.initialize("Data/Passages.txt");
        
        std::cout << "Inserire comandi: " << std::endl;
        std::cout << "(Comandi Disponibili: set_time <valore>[m], stats, reset, exit)" << std::endl;

        //ciclo per i comandi
        std::string cmd;
        std::cout << "\n> ";
        while (std::getline(std::cin, cmd)) {
            if (cmd == "exit") {
                break;
            }
            if (cmd.empty()) {
                std::cout << "> ";
                continue;
            }
            try {
                tutor.executeCommand(cmd);
            } catch (const std::exception& e) {
                std::cout << "comando non riconosciuto" << std::endl;
            }

            std::cout << "> ";
        }
    } catch (const std::exception& e) {
        std::cerr << "\nerrore " << e.what() << std::endl;
        return 1;
    }

    std::cout << "programma terminato" << std::endl;
    return 0;
}