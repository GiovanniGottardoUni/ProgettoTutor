#ifndef TUTOR_H
#define TUTOR_H

#include "Highway.h"
#include "SupportStructs.h"
#include <map>
#include <vector>
#include <string>

/**
 * @struct Sanction
 * @brief Rappresenta una sanzione emessa dal sistema Tutor.
 * 
 * la sanzione include plate del veicolo, ID dei varchi di entrata e uscita,
 * velocità media calcolata e gli orari di transito.
 */
struct Sanction {
    std::string plate;
    size_t gate_id_in;
    size_t gate_id_out;
    double avg_speed;
    double time_in;
    double time_out;
};
/**
 * @class Tutor
 * @brief Sistema Tutor per il monitoraggio della velocità dei veicoli su un'autostrada.
 * 
 * Il sistema carica i dati di transito dai varchi, calcola le velocità medie
 * tra i varchi e emette sanzioni per le violazioni dei limiti di velocità.
 */
class Tutor {
private:
    const Highway& highway;                  // Riferimento all'autostrada monitorata
    double current_time = 0.0;               // Tempo corrente della simulazione
    
    std::vector<Transit> passage_log;        // Log ordinato dei transiti
    size_t next_passage_index = 0;           // Indice del prossimo transito da processare         
    
    
    std::map<std::string, Transit> active_transits;  // Veicoli attivi con ultimo transito noto
    std::vector<Sanction> recorded_sanctions;        // Sanzioni emesse

    std::map<size_t, int> gate_traffic_count;   // Conteggio traffico per varco
    double total_speed_sum = 0.0;               // Somma delle velocità
    long total_speed_measurements = 0;          // Numero di misurazioni velocità

public:
    /**
     * @brief Costruttore della classe Tutor.
     * @param a Riferimento all'autostrada da monitorare.
     */
    explicit Tutor(const Highway& a);
    
    /**
     * @brief Inizializza il sistema Tutor caricando i dati di transito da un file.
     * @param passages_file Percorso del file contenente i dati di transito.
     * @throw std::runtime_error se il file non può essere aperto.
     * 
     * Il file di passaggi deve essere formattato con righe contenenti:
     * <gate_id> <plate> <instant>
     */
    void initialize(const std::string& passages_file);
    
    /**
     * @brief Esegue un comando dato come stringa.
     * @param command_line Comando da eseguire.
     * @throw std::invalid_argument se il comando è sconosciuto.
     * 
     * I comandi supportati sono:
     * - set_time <valore>[m]: Avanza il tempo di simulazione di <valore> secondi o minuti (se 'm' è specificato).
     * - stats: Stampa le statistiche correnti del sistema Tutor.
     * - reset: Resetta lo stato del sistema Tutor.
     * - exit: Termina l'esecuzione del programma.
     */
    void executeCommand(const std::string& command_line);

private:
    /** 
     * @brief Stampa le statistiche correnti del sistema Tutor.
     * Include numero di sanzioni, velocità media e traffico per varco.
     */
    void printStats() const;

    /** 
     * @brief Aggiorna la simulazione fino a un nuovo orario specificato.
     * @param new_time Nuovo orario fino al quale aggiornare la simulazione.
     */
    void updateSimulation(double new_time);

    /** 
     * @brief Processa un singolo passaggio di un veicolo attraverso un varco.
     * @param current_transit Dati del transito corrente da processare.
     */
    void processPassage(const Transit& current_transit);

    /** 
     * @brief Imposta il tempo della simulazione aggiungendo i secondi specificati.
     * @param seconds_to_add Secondi da aggiungere al tempo corrente.
     */
    void setTime(double seconds_to_add);

    /** 
     * @brief Resetta lo stato del sistema Tutor.
     * Cancella tutti i dati di transito, sanzioni e statistiche.
     */
    void reset();
};

#endif