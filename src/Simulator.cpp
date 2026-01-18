#include "Simulator.h"
#include <fstream>
#include <iomanip>
#include <iostream>

std::string Simulator::generatePlate() {
    std::uniform_int_distribution<> letters('A', 'Z');
    std::uniform_int_distribution<> numbers(0, 9);
    std::string t = "";
    t += (char)letters(generator); 
    t += (char)letters(generator);
    t += "-";
    t += std::to_string(numbers(generator)) + std::to_string(numbers(generator)) + std::to_string(numbers(generator));
    t += "-";
    t += (char)letters(generator); 
    t += (char)letters(generator);
    return t;
}

std::pair<GateIndex, GateIndex> Simulator::choosePath(const Highway& highway) {
    size_t nJunctions = highway.getExitCount();
    
    // 1. Sceglie un ingresso che NON sia l'ultimo (da 1 a N-1)
    std::uniform_int_distribution<size_t> distIn(1, nJunctions - 1);
    GateIndex entry = distIn(generator);
    
    // 2. Sceglie un'uscita tra quelle che vengono DOPO l'ingresso scelto
    std::uniform_int_distribution<size_t> distOut(entry + 1, nJunctions);
    GateIndex exit = distOut(generator);
    
    return {entry, exit};
}

std::vector<SegmentProfile> Simulator::generateSpeedProfile(double total_distance) {
    std::uniform_int_distribution<> distV(80, 190); // Velocità tra 80 e 190
    std::uniform_int_distribution<> distT(5, 15);   // Tempo tra 5 e 15 minuti
    
    std::vector<SegmentProfile> p;
    double kmTraveled = 0;
    
    while (kmTraveled < total_distance) {
        int v = distV(generator);
        double t_sec = distT(generator) * 60.0;
        double d = (v / 3600.0) * t_sec;
        
        // Se superiamo la distanza totale, accorciamo l'ultimo tratto
        if (kmTraveled + d > total_distance) {
            d = total_distance - kmTraveled;
            // t = d / v (convertito in secondi)
            t_sec = d / (v / 3600.0);
        }
        
        p.push_back({v, t_sec});
        kmTraveled += d;
    }
    return p;
}

void Simulator::runSimulation(const Highway& a) {
    std::ofstream fPass("Data/Passages.txt"); 
    if(fPass.is_open()) fPass.close(); // Pulisce file esistente
    
    // Pulisce anche Runs.txt all'inizio
    std::ofstream fRuns("Data/Runs.txt");
    if(fRuns.is_open()) fRuns.close();

    for (int i = 0; i < NUM_VEHICLES; ++i) {
        auto path = choosePath(a);
        
        SimulatedVehicle v;
        v.plate = generatePlate();
        v.entry_gate_id = path.first;
        v.exit_gate_id = path.second;
        v.departure_time = startTimeCalculator();
        
        // Calcolo distanza tra svincolo entrata e uscita
        double km_entry = a.getExitById(v.entry_gate_id)->getKm();
        double km_exit = a.getExitById(v.exit_gate_id)->getKm();
        
        v.profile = generateSpeedProfile(km_exit - km_entry);
        
        writeRuns("Data/Runs.txt", v, i == 0);
        
        auto transits = calculateVehicleTransits(a, v);
        writePassages("Data/Passages.txt", transits);
    }
}

double Simulator::startTimeCalculator() {
    std::uniform_real_distribution<> distP(0.5, 10.0);
    last_start_moment += distP(generator);
    return last_start_moment;
}

std::vector<Transit> Simulator::calculateVehicleTransits(const Highway& a, const SimulatedVehicle& v) {
    std::vector<Transit> transits;
    double km_in = a.getExitById(v.entry_gate_id)->getKm();
    double km_out = a.getExitById(v.exit_gate_id)->getKm();

    // Itera su tutti i varchi per vedere quali attraversa
    for (size_t i = 0; i < a.getGateCount(); ++i) {
        const Gate* gate = a.getGate(i);
        
        // Se il varco è compreso tra entrata e uscita
        if (gate->getKm() > km_in && gate->getKm() < km_out) {
            
            double d_missing = gate->getKm() - km_in;
            double t_accumulated = v.departure_time;
            
            // Scorri il profilo per calcolare il tempo esatto al varco
            for (auto& segment : v.profile) {
                double v_km_s = segment.speed / 3600.0;
                double d_segment = v_km_s * segment.time_seconds;
                
                if (d_missing <= d_segment) {
                    // Trovato il segmento dove passa il varco
                    double time_in_segment = d_missing / v_km_s;
                    transits.push_back({gate->getId(), v.plate, t_accumulated + time_in_segment});
                    break;
                }
                
                d_missing -= d_segment;
                t_accumulated += segment.time_seconds;
            }
        }
    }
    return transits;
}

void Simulator::writeRuns(const std::string& filename, const SimulatedVehicle& v, bool first) {
    // Append mode sempre attivo (pulizia fatta in runSimulation)
    std::ofstream f(filename, std::ios::app);
    f << v.plate << " " << v.entry_gate_id << " " << v.exit_gate_id << " " 
      << std::fixed << std::setprecision(2) << v.departure_time;
      
    for (size_t i = 0; i < v.profile.size(); ++i) {
        f << " <" << v.profile[i].speed << " " << (int)(v.profile[i].time_seconds / 60) << ">" 
          << (i == v.profile.size() - 1 ? "" : ",");
    }
    f << "\n";
}

void Simulator::writePassages(const std::string& filename, const std::vector<Transit>& transits) {
    std::ofstream f(filename, std::ios::app);
    for (auto& t : transits) {
        f << t.gate_id << " " << t.plate << " " << std::fixed << std::setprecision(2) << t.instant << "\n";
    }
}