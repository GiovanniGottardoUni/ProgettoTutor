#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Highway.h"
#include "SupportStructs.h"
#include <random>

/**
 * @brief Alias per indicare l'indice di un varco (gate) nell'autostrada.
 */
using GateIndex = size_t;

/**
 * @brief Classe che simula il traffico veicolare su un'autostrada.
 * 
 * Genera veicoli con targhe casuali, sceglie percorsi di ingresso e uscita,
 * e crea profili di velocità per ogni veicolo. Scrive i dettagli dei percorsi
 * e i transits ai varchi su file.
 */
class Simulator {

    /**
     * @brief Numero di veicoli da simulare.
     */
    static constexpr int NUM_VEHICLES = 10000;
    
    /**
     * @brief Intervallo di velocità minima e massima (km/h) per i veicoli.
     */
    static constexpr double V_MIN = 80.0, V_MAX = 190.0;

    /**
     * @brief Intervallo di tempo minimo e massimo per la generazione dell'istante di partenza (minuti).
     */
    static constexpr int T_MIN = 5, T_MAX = 15;

    /**
     * @brief Intervallo di tempo minimo e massimo tra le partenze di veicoli consecutivi (minuti).
     */
    static constexpr double DT_START_MIN = 0.5, DT_START_MAX = 10.0;

    /**
     * @brief Ultimo istante di partenza calcolato per i veicoli simulati.
     */
    double last_start_moment = 0.0;

    /**
     * @brief Generatore di numeri casuali.
     */
    std::mt19937 generator;

public:

    /**
     * @brief Costruttore della classe Simulator.
     * 
     * Inizializza il generatore di numeri casuali.
     */
    Simulator() : generator(std::random_device{}()) {}

    /**
     * @brief Esegue la simulazione del traffico sull'autostrada data.
     * @param highway Riferimento costante all'oggetto Highway su cui simulare il traffico.
     * 
     * Genera veicoli, calcola i loro percorsi e profili di velocità,
     * e scrive i risultati su file.
     */
    void runSimulation(const Highway& highway);

    /**
    * @brief Restituisce il numero di veicoli simulati.
    * @return Numero di veicoli.
    */
   
    static int getNumVehicles() { return NUM_VEHICLES; }

private:
    /**
     * @brief Genera una targa casuale per un veicolo.
     * @return Una stringa rappresentante la targa generata.
     */
    std::string generatePlate();

    /**
     * @brief Sceglie un percorso casuale (ingresso e uscita) sull'Highway.
     * @param highway Riferimento costante all'oggetto Highway.
     * @return Una coppia di GateIndex rappresentante gli indici dei varchi di ingresso e uscita.
     */
    std::pair<GateIndex, GateIndex> choosePath(const Highway& highway);
    /**
     * @brief Calcola l'instant di partenza per un nuovo veicolo.
     * @return Un double rappresentante l'instant di partenza in secondi.
     */
    double startTimeCalculator();

    /**
     * @brief Genera un profile di velocità per un veicolo su una data distanza.
     * @param total_distance La distanza totale del percorso in chilometri.
     * @return Un vettore di SegmentProfile rappresentante il profile di velocità.
     */
    std::vector<SegmentProfile> generateSpeedProfile(double total_distance);

    /**
     * @brief Calcola i transits di un veicolo simulato attraverso i varchi dell'Highway.
     * @param highway Riferimento costante all'oggetto Highway.
     * @param vehicle Riferimento costante all'oggetto SimulatedVehicle.
     * @return Un vettore di Transit rappresentante i transiti del veicolo.
     */
    std::vector<Transit> calculateVehicleTransits(const Highway& highway, const SimulatedVehicle& vehicle);

    /**
     * @brief Scrive i dettagli del percorso di un veicolo su file.
     * @param filename Il nome del file in cui scrivere.
     * @param vehicle Riferimento costante all'oggetto SimulatedVehicle.
     * @param first Booleano che indica se è il primo veicolo (per la gestione dell'header).
     */
    void writeRuns(const std::string& filename, const SimulatedVehicle& vehicle, bool first);

    /**
     * @brief Scrive i transiti di un veicolo su file.
     * @param filename Il nome del file in cui scrivere
     * @param transits Vettore di Transit da scrivere.
     */
    void writePassages(const std::string& filename, const std::vector<Transit>& transits);

   };

#endif