#ifndef HIGHWAY_H
#define HIGHWAY_H

#include <vector>
#include <string>
#include <memory>

/**
 * @class HighwayNode
 * @brief Classe base astratta che rappresenta un nodo dell'autostrada.
 *
 * Un nodo è identificato dalla sua posizione chilometrica
 * rispetto all'origine (Km 0). Questa classe è la base
 * per i nodi di tipo Gate e TollExit.
 */
class HighwayNode {
protected:
    /**
     * @brief Posizione del nodo in chilometri rispetto al Km 0.
     */
    double km_;

public:
    /**
     * @brief Costruttore.
     * @param km Posizione del nodo rispetto al Km 0.
     */
    explicit HighwayNode(double km);

    /**
     * @brief Distruttore virtuale per la gestione polimorfica.
     */
    virtual ~HighwayNode() = default;

    /**
     * @brief Restituisce la posizione chilometrica del nodo.
     * @return Posizione in chilometri.
     */
    double getKm() const;

    /**
     * @brief Restituisce il tipo del nodo.
     * @return 'V' se Gate, 'S' se TollExit.
     */
    virtual char getType() const = 0;
};

/**
 * @class TollExit
 * @brief Rappresenta uno svincolo autostradale.
 */
class TollExit : public HighwayNode {
private:
    /**
     * @brief Identificativo univoco dello svincolo.
     */
    size_t exit_id_;

public:
    /**
     * @brief Costruttore dello svincolo.
     *
     * L'identificativo dello svincolo viene inizializzato automaticamente a 0
     * e successivamente assegnato dal sistema.
     *
     * @param km Posizione dello svincolo rispetto al Km 0.
     */
    explicit TollExit(double km);

    /**
     * @brief Assegna l'identificativo allo svincolo.
     * @param id Identificativo univoco assegnato dal sistema.
     */
    void setId(size_t id);

    /**
     * @brief Restituisce l'identificativo dello svincolo.
     * @return ID dello svincolo.
     */
    size_t getId() const;

    /**
     * @brief Restituisce il tipo del nodo.
     * @return Carattere 'S'.
     * @override
     */
    char getType() const override;
};

/**
 * @class Gate
 * @brief Rappresenta un varco autostradale.
 */
class Gate : public HighwayNode {
private:
    /**
     * @brief Identificativo univoco del varco.
     */
    size_t gate_id_;

public:
    /**
     * @brief Costruttore del varco.
     *
     * L'identificativo del varco viene inizializzato automaticamente a 0
     * e successivamente assegnato dal sistema in base all'ordinamento
     * chilometrico.
     *
     * @param km Posizione del varco rispetto al Km 0.
     */
    explicit Gate(double km);

    /**
     * @brief Assegna l'identificativo al varco.
     * @param id Identificativo assegnato in ordine crescente di distanza.
     */
    void setId(size_t id);

    /**
     * @brief Restituisce l'identificativo del varco.
     * @return ID del varco.
     */
    size_t getId() const;

    /**
     * @brief Restituisce il tipo del nodo.
     * @return Carattere 'V'.
     * @override
     */
    char getType() const override;
};

/**
 * @class Highway
 * @brief Modella un'autostrada composta da varchi e svincoli.
 *
 * La classe possiede tutti i nodi dell'autostrada e fornisce
 * accesso ottimizzato ai soli varchi per il calcolo delle distanze.
 */
class Highway {
private:
    /**
     * @brief Contenitore proprietario di tutti i nodi dell'autostrada.
     */
    std::vector<std::unique_ptr<HighwayNode>> all_nodes;

    /**
     * @brief Vettore di puntatori osservatori ai varchi indicizzati.
     */
    std::vector<Gate*> indexed_gates;

    /**
     * @brief Vettore di puntatori osservatori agli svincoli indicizzati.
     */
    std::vector<TollExit*> indexed_exits;

public:
    /**
     * @brief Costruttore dell'autostrada.
     * @param path Percorso del file Highway.txt.
     */
    explicit Highway(const std::string& path);

    /**
     * @brief Calcola la distanza chilometrica tra due varchi.
     * @param id1 Identificativo del primo varco.
     * @param id2 Identificativo del secondo varco.
     * @return Distanza in chilometri tra i due varchi.
     */
    double getDistanceBetweenGates(size_t id1, size_t id2) const;

    /**
     * @brief Restituisce un varco dato il suo indice.
     * @param index Indice del varco.
     * @return Puntatore al varco.
     */
    const Gate* getGate(size_t index) const;

    /**
     * @brief Restituisce il numero totale di varchi.
     * @return Numero di varchi.
     */
    size_t getGateCount() const;

    /**
     * @brief Restituisce il numero totale di svincoli.
     * @return Numero di svincoli.
     */
    size_t getExitCount() const;

    /**
     * @brief Restituisce uno svincolo dato il suo identificativo.
     * @param id Identificativo dello svincolo.
     * @return Puntatore allo svincolo.
     */
    const TollExit* getExitById(size_t id) const;


private:
    /**
     * @brief Legge e analizza il file di descrizione dell'autostrada.
     * @param path Percorso del file di input.
     */
    void readFile(const std::string& path);

    /**
     * @brief Ordina tutti i nodi in base alla posizione chilometrica crescente.
     */
    void sortNodes();

    /**
     * @brief Assegna identificativi univoci a varchi e svincoli.
     */
    void assignIds();

    /**
     * @brief Verifica la validità strutturale dell'autostrada.
     */
    void validateStructure();

    /**
     * @brief Popola i vettori dei varchi e degli svincolii ndicizzati.
     */
    void populateIndexedNodes();
};

#endif