#include "Tutor.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <iomanip>
#include <stdexcept>

Tutor::Tutor(const Highway& a) : highway(a) {}

void Tutor::initialize(const std::string& passages_file) {
    std::ifstream file(passages_file);
    if (!file) throw std::runtime_error("Errore: Non è possibile aprire " + passages_file);

    Transit t;
    
    while (file >> t.gate_id >> t.plate >> t.instant) {
        passage_log.push_back(t);
    }

    std::sort(passage_log.begin(), passage_log.end(), [](const Transit& a, const Transit& b) {
        return a.instant < b.instant;
    });
}

void Tutor::executeCommand(const std::string& command_line) {
    std::stringstream ss(command_line);
    std::string cmd;
    ss >> cmd;

    if (cmd == "set_time") {
        std::string value_str;
        if (!(ss >> value_str)) {
            std::cout << "Errore: Manca parametro" << std::endl;
            return;
        }

        bool is_minutes = false;
        std::string num_part = value_str;

        if (!num_part.empty() && num_part.back() == 'm') {
            is_minutes = true;
            num_part.pop_back(); 
        }

        double input_val = 0.0;
        size_t chars_processed = 0;

        try {
            if (num_part.empty()) throw std::invalid_argument("Valore Numerico Richiesto");
            input_val = std::stod(num_part, &chars_processed);

            if (chars_processed != num_part.size()) {
                throw std::invalid_argument("Carattere non valido trovato");
            }
        } catch (const std::exception&) {
            std::cout << "Errore: Formato non valido '" << value_str << "'. Usa un numero (es : 20, 5m)." << std::endl;
            return;
        }

        if (input_val < 0) {
            std::cout << "Errore: Il tempo non può essere negativo." << std::endl;
            return;
        }

        double seconds = 0.0;
        if(is_minutes){
            seconds = input_val * 60.0;
        }
        else{
            seconds = input_val;
        }
        setTime(seconds);

    } else if (cmd == "stats") {
        printStats();

    } else if (cmd == "reset") {
        reset();

    } else {
        std::cout << "Comando sconosciuto. Comandi disponibili: set_time <val>[m], stats, reset, exit" << std::endl;
    }
}

void Tutor::setTime(double seconds_to_add) {
    double new_time = current_time + seconds_to_add;
    updateSimulation(new_time);
    current_time = new_time;
}

void Tutor::reset() {
    current_time = 0;
    next_passage_index = 0;
    active_transits.clear();
    recorded_sanctions.clear();
    gate_traffic_count.clear();
    total_speed_sum = 0;
    total_speed_measurements = 0;
    std::cout << "Reset completato." << std::endl;
}

void Tutor::updateSimulation(double new_time) {
    while (next_passage_index < passage_log.size() && passage_log[next_passage_index].instant <= new_time) {
        processPassage(passage_log[next_passage_index]);
        next_passage_index++;
    }
}

void Tutor::processPassage(const Transit& current_t) {
    gate_traffic_count[current_t.gate_id]++;

    auto it = active_transits.find(current_t.plate);
    if (it != active_transits.end()) {
        const Transit& prev_t = it->second;
        
        double km_out = highway.getGate(current_t.gate_id - 1)->getKm();
        double km_in = highway.getGate(prev_t.gate_id - 1)->getKm();
        
        double dist_km = km_out - km_in;
        double time_h = (current_t.instant - prev_t.instant) / 3600.0; 

        if (time_h > 0 && dist_km > 0) {
            double avg_speed = dist_km / time_h;

            total_speed_sum += avg_speed;
            total_speed_measurements++;

            if (avg_speed > 130.0) {
                Sanction s;
                s.plate = current_t.plate;     
                s.gate_id_in = prev_t.gate_id; 
                s.gate_id_out = current_t.gate_id;
                s.avg_speed = avg_speed;
                s.time_in = prev_t.instant;    
                s.time_out = current_t.instant;
                
                recorded_sanctions.push_back(s);

                std::cout << "[SANZIONE] Targa: " << s.plate 
                          << " | Tratta: " << s.gate_id_in << "->" << s.gate_id_out 
                          << " | Velocita' Media: " << std::fixed << std::setprecision(2) << s.avg_speed << " km/h"
                          << " | Orari Passaggio Varchi: " << std::fixed << std::setprecision(1) << s.time_in << "s -> " << s.time_out << "s"
                          << std::endl;
            }
        }
    }
    active_transits[current_t.plate] = current_t;
}

void Tutor::printStats() const {
    std::cout << "\n--- Statistiche Tutor ---" << std::endl;
    
    for (size_t i = 1; i <= highway.getGateCount(); ++i) {
        
        int count;
        if (gate_traffic_count.count(i) > 0) {
            count = gate_traffic_count.at(i);
        } else {
            count = 0;
        }

        double vehicles_per_min;
        if (current_time > 0) {
            vehicles_per_min = count / (current_time / 60.0);
        } else {
            vehicles_per_min = 0.0;
        }
        
        std::cout << "Varco " << i << ": " << count << " transiti (" 
                  << std::fixed << std::setprecision(2) << vehicles_per_min << " veicoli/minuto)" << std::endl;
    }

    double global_avg;
    if (total_speed_measurements > 0) {
        global_avg = total_speed_sum / total_speed_measurements;
    } else {
        global_avg = 0.0;
    }

    std::cout << "Velocita' Media: " << std::fixed << std::setprecision(2) << global_avg << " km/h" << std::endl;
    std::cout << "Sanzioni Totali: " << recorded_sanctions.size() << std::endl;
    std::cout << "-------------------------\n" << std::endl;
}