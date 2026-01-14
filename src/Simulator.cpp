#include "Simulator.h"
#include <fstream>
#include <iomanip>

std::string Simulatore::generaTarga() {
    std::uniform_int_distribution<> lettere('A', 'Z');
    std::uniform_int_distribution<> cifre(0, 9);
    std::string t = "";
    t += (char)lettere(generatore); t += (char)lettere(generatore);
    t += "-";
    t += std::to_string(cifre(generatore)) + std::to_string(cifre(generatore)) + std::to_string(cifre(generatore));
    t += "-";
    t += (char)lettere(generatore); t += (char)lettere(generatore);
    return t;
}

std::pair<size_t, size_t> Simulatore::scegliPercorso(const Autostrada& a) {
    size_t nSvincoli = a.getNumeroSvincoli();
    
    // 1. Scegli un ingresso che NON sia l'ultimo (da 1 a N-1)
    std::uniform_int_distribution<size_t> distIn(1, nSvincoli - 1);
    size_t in = distIn(generatore);
    
    // 2. Scegli un'uscita tra quelle che vengono DOPO l'ingresso scelto
    // In questo modo il loop non serve nemmeno, è matematicamente sicuro
    std::uniform_int_distribution<size_t> distOut(in + 1, nSvincoli);
    size_t out = distOut(generatore);
    
    return {in, out};
}


std::vector<ProfiloTratto> Simulatore::generaProfiloVelocita(double distanza_totale) {
    std::uniform_int_distribution<> distV(80, 190);
    std::uniform_int_distribution<> distT(5, 15);
    std::vector<ProfiloTratto> p;
    double km_fatti = 0;
    while (km_fatti < distanza_totale) {
        int v = distV(generatore);
        double t_sec = distT(generatore) * 60.0;
        double d = (v / 3600.0) * t_sec;
        if (km_fatti + d > distanza_totale) {
            t_sec = (distanza_totale - km_fatti) / (v / 3600.0);
            d = distanza_totale - km_fatti;
        }
        p.push_back({v, t_sec});
        km_fatti += d;
    }
    return p;
}

void Simulatore::eseguiSimulazione(const Autostrada& a) {
    std::ofstream fPass("Data/Passages.txt"); fPass.close(); // Pulisce file
    for (int i = 0; i < NUM_VEICOLI; ++i) {
        auto percorso = scegliPercorso(a);
        VeicoloSimulato v;
        v.targa = generaTarga();
        v.id_ingresso = percorso.first;
        v.id_uscita = percorso.second;
        v.istante_partenza = calcolaIstantePartenza();
        v.profilo = generaProfiloVelocita(a.getSvincoloById(v.id_uscita)->getKm() - a.getSvincoloById(v.id_ingresso)->getKm());
        
        scriviRuns("Data/Runs.txt", v, i == 0);
        auto transiti = calcolaTransitiVeicolo(a, v);
        scriviPassaggi("Data/Passages.txt", transiti);
    }
}

double Simulatore::calcolaIstantePartenza() {
    std::uniform_real_distribution<> distP(0.5, 10.0);
    ultimo_istante_partenza += distP(generatore);
    return ultimo_istante_partenza;
}

std::vector<Transito> Simulatore::calcolaTransitiVeicolo(const Autostrada& a, const VeicoloSimulato& v) {
    std::vector<Transito> transiti;
    double km_in = a.getSvincoloById(v.id_ingresso)->getKm();
    double km_out = a.getSvincoloById(v.id_uscita)->getKm();

    for (size_t i = 0; i < a.getNumeroVarchi(); ++i) {
        const Varco* varco = a.getVarco(i);
        if (varco->getKm() > km_in && varco->getKm() < km_out) {
            double d_mancante = varco->getKm() - km_in;
            double t_accumulato = v.istante_partenza;
            for (auto& tratto : v.profilo) {
                double d_tratto = (tratto.velocita / 3600.0) * tratto.tempo_secondi;
                if (d_mancante <= d_tratto) {
                    transiti.push_back({varco->getId(), v.targa, t_accumulato + (d_mancante / (tratto.velocita / 3600.0))});
                    break;
                }
                d_mancante -= d_tratto;
                t_accumulato += tratto.tempo_secondi;
            }
        }
    }
    return transiti;
}

void Simulatore::scriviRuns(const std::string& filename, const VeicoloSimulato& v, bool first) {
    std::ofstream f(filename, first ? std::ios::out : std::ios::app);
    f << v.targa << " " << v.id_ingresso << " " << v.id_uscita << " " << std::fixed << std::setprecision(2) << v.istante_partenza;
    for (size_t i = 0; i < v.profilo.size(); ++i) {
        f << " <" << v.profilo[i].velocita << " " << (int)(v.profilo[i].tempo_secondi / 60) << ">" << (i == v.profilo.size() - 1 ? "" : ",");
    }
    f << "\n";
}

void Simulatore::scriviPassaggi(const std::string& filename, const std::vector<Transito>& transiti) {
    std::ofstream f(filename, std::ios::app);
    for (auto& t : transiti) f << t.id_varco << " " << t.targa << " " << std::fixed << std::setprecision(2) << t.istante << "\n";
}