#ifndef SIMULATOR_H
#define SIMULATOR_H

#include "Highway.h"
#include "SupportStructs.h"
#include <random>

class Simulatore {
    static constexpr int NUM_VEICOLI = 10000;
    static constexpr double V_MIN = 80.0, V_MAX = 190.0;
    static constexpr int T_MIN = 5, T_MAX = 15;
    static constexpr double DT_PARTENZA_MIN = 0.5, DT_PARTENZA_MAX = 10.0;

    double ultimo_istante_partenza = 0.0;
    std::mt19937 generatore;

public:
    Simulatore() : generatore(std::random_device{}()) {}
    void eseguiSimulazione(const Autostrada& a);

private:
    std::string generaTarga();
    std::pair<size_t, size_t> scegliPercorso(const Autostrada& a);
    double calcolaIstantePartenza();
    std::vector<ProfiloTratto> generaProfiloVelocita(double distanza_totale);
    std::vector<Transito> calcolaTransitiVeicolo(const Autostrada& a, const VeicoloSimulato& v);
    void scriviRuns(const std::string& filename, const VeicoloSimulato& v, bool first);
    void scriviPassaggi(const std::string& filename, const std::vector<Transito>& transiti);
};
#endif