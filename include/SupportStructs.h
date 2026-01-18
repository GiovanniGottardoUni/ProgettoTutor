#ifndef SUPPORT_STRUCTS_H
#define SUPPORT_STRUCTS_H

#include <string>
#include <vector>

/**
 * @struct SegmentProfile
 * @brief Rappresenta il profilo di percorrenza di un veicolo su un segment.
 *
 * Contiene la velocità media e il tempo impiegato in secondi per un segment
 * tra due nodi dell'autostrada.
 */
struct SegmentProfile {
    /**
     * @brief Velocità media del veicolo sul segment (km/h).
     */
    int speed;

    /**
     * @brief Tempo impiegato sul segment, in secondi.
     */
    double time_seconds;
};

/**
 * @struct SimulatedVehicle
 * @brief Rappresenta un veicolo simulato durante la percorrenza dell'autostrada.
 *
 * Contiene dati identificativi, ingressi/uscite e il profilo di percorrenza
 * su tutti i tratti attraversati.
 */
struct SimulatedVehicle {
    /**
     * @brief Targa del veicolo.
     */
    std::string plate;

    /**
     * @brief Identificativo del gate di ingresso.
     */
    size_t entry_gate_id;

    /**
     * @brief Identificativo del gate di uscita.
     */
    size_t exit_gate_id;

    /**
     * @brief Istante di partenza del veicolo (secondi o timestamp simulato).
     */
    double departure_time;

    /**
     * @brief Profilo dei tratti percorsi dal veicolo.
     *
     * Ogni elemento rappresenta un segment tra due nodi consecutivi
     * e contiene velocità media e tempo impiegato.
     */
    std::vector<SegmentProfile> profile;
};

/**
 * @struct Transit
 * @brief Rappresenta un transito registrato di un veicolo su un gate.
 *
 * Contiene il gate attraversato, la targa del veicolo e l'istante del transito.
 */
struct Transit {
    /**
     * @brief Identificativo del gate attraversato.
     */
    size_t gate_id;

    /**
     * @brief Targa del veicolo.
     */
    std::string plate;

    /**
     * @brief Istante di passaggio sul gate (secondi o timestamp simulato).
     */
    double instant;
};

#endif