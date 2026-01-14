//header contenente tutte le struct di supporto usate nel programma

#ifndef SUPPORT_STRUCTS_H
#define SUPPORT_STRUCTS_H

#include <string>
#include <vector>

struct ProfiloTratto {
    int velocita;
    double tempo_secondi;
};

struct VeicoloSimulato {
    std::string targa;
    size_t id_ingresso;
    size_t id_uscita;
    double istante_partenza;
    std::vector<ProfiloTratto> profilo;
};

struct Transito {
    size_t id_varco;
    std::string targa;
    double istante;
};
#endif