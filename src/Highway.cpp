#include "Highway.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <iomanip>

Autostrada::Autostrada(const std::string& path) {
    leggiFile(path);
    ordinaNodi();
    assegnaID();
    validaStruttura();
    popolaVarchiIndicizzati();
}

void Autostrada::leggiFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Impossibile aprire Highway.txt");
    double km; char tipo;
    while (file >> km >> tipo) {
        if (tipo == 'V') tutti_nodi.push_back(std::unique_ptr<Varco>(new Varco(km)));
        else tutti_nodi.push_back(std::unique_ptr<Svincolo>(new Svincolo(km)));
    }
}

void Autostrada::ordinaNodi() {
    std::sort(tutti_nodi.begin(), tutti_nodi.end(), [](const std::unique_ptr<NodoAutostradale>& a, const std::unique_ptr<NodoAutostradale>& b) {
        return a->getKm() < b->getKm();
    });
}

void Autostrada::assegnaID() {
    size_t v_id = 1, s_id = 1;
    for (auto& n : tutti_nodi) {
        if (n->getType() == 'V') static_cast<Varco*>(n.get())->setId(v_id++);
        else static_cast<Svincolo*>(n.get())->setId(s_id++);
    }
}

void Autostrada::stampaMappa() const {
    std::cout << "\n--- CONFIGURAZIONE AUTOSTRADA ---" << std::endl;
    std::cout << std::left << std::setw(10) << "KM" 
              << std::setw(10) << "TIPO" 
              << std::setw(10) << "ID" << std::endl;
    std::cout << "----------------------------------" << std::endl;

    for (const auto& nodo : tutti_nodi) {
        double km = nodo->getKm();
        char tipo = nodo->getType();
        size_t id = 0;

        // Usiamo il cast per recuperare l'ID in base al tipo reale dell'oggetto
        if (tipo == 'S') {
            id = static_cast<Svincolo*>(nodo.get())->getId();
        } else if (tipo == 'V') {
            id = static_cast<Varco*>(nodo.get())->getId();
        }

        std::cout << std::left << std::setw(10) << std::fixed << std::setprecision(1) << km 
                  << std::setw(10) << (tipo == 'S' ? "Svincolo" : "Varco") 
                  << std::setw(10) << id << std::endl;
    }
    std::cout << "----------------------------------\n" << std::endl;
}

void Autostrada::validaStruttura() {
    // ASSUNZIONE: tutti_nodi deve essere già stato ordinato per KM qui!

    // 1. Controllo numero minimo di varchi (almeno 2)
    int vCount = 0;
    for (auto& n : tutti_nodi) if (n->getType() == 'V') vCount++;
    
    if (vCount < 2) {
        throw std::runtime_error("Errore: Devono esserci almeno 2 varchi.");
    }

    // 2. Controllo Svincoli alle estremità (Vincolo PDF: svincolo prima del primo varco e dopo l'ultimo)
    if (tutti_nodi.front()->getType() != 'S') {
        throw std::runtime_error("Errore: Il primo elemento dell'autostrada deve essere uno svincolo.");
    }
    if (tutti_nodi.back()->getType() != 'S') {
        throw std::runtime_error("Errore: L'ultimo elemento dell'autostrada deve essere uno svincolo.");
    }

    // 3. Controllo distanze e sovrapposizioni
    for (size_t i = 0; i < tutti_nodi.size() - 1; ++i) {
        double dist = tutti_nodi[i+1]->getKm() - tutti_nodi[i]->getKm();
        
        // Protezione extra: due nodi non possono stare nello stesso identico punto
        if (dist <= 0) {
            throw std::runtime_error("Errore: Due nodi hanno lo stesso chilometraggio o sono disordinati al km " + std::to_string(tutti_nodi[i]->getKm()));
        }

        char tipoAttuale = tutti_nodi[i]->getType();
        char tipoProssimo = tutti_nodi[i+1]->getType();

        // Vincolo PDF: Distanza minima 1km tra S e V (in qualunque ordine)
        if (tipoAttuale != tipoProssimo) {
            if (dist < 1.0) {
                throw std::runtime_error("Errore: Distanza < 1km tra Svincolo e Varco tra km " + 
                                         std::to_string(tutti_nodi[i]->getKm()) + " e " + 
                                         std::to_string(tutti_nodi[i+1]->getKm()));
            }
        }
    }
}

void Autostrada::popolaVarchiIndicizzati() {
    for (auto& n : tutti_nodi) {
        if (n->getType() == 'V') varchi_indicizzati.push_back(static_cast<Varco*>(n.get()));
        else svincoli_indicizzati.push_back(static_cast<Svincolo*>(n.get()));
    }
}