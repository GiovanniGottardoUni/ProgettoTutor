#include "Highway.h"
#include <fstream>
#include <algorithm>
#include <stdexcept>
#include <iostream>
#include <iomanip>
#include <cmath>

Highway::Highway(const std::string& path) {
    readFile(path);
    sortNodes();
    assignIds();
    validateStructure();
    populateIndexedNodes();
}

void Highway::readFile(const std::string& path) {
    std::ifstream file(path);
    if (!file) throw std::runtime_error("Impossible to open " + path);

    double km;
    char tipo;
    while (file >> km >> tipo) {
        if (tipo == 'V') all_nodes.push_back(std::unique_ptr<Gate>(new Gate(km)));
        else all_nodes.push_back(std::unique_ptr<TollExit>(new TollExit(km)));
    }
}

void Highway::sortNodes() {
    std::sort(all_nodes.begin(), all_nodes.end(),
              [](const std::unique_ptr<HighwayNode>& a, const std::unique_ptr<HighwayNode>& b) {
                  return a->getKm() < b->getKm();
              });
}

void Highway::assignIds() {
    size_t v_id = 1, s_id = 1;
    for (auto& n : all_nodes) {
        if (n->getType() == 'V') static_cast<Gate*>(n.get())->setId(v_id++);
        else static_cast<TollExit*>(n.get())->setId(s_id++);
    }
}

void Highway::validateStructure() {
    int vCount = 0;
    for (auto& n : all_nodes) if (n->getType() == 'V') vCount++;
    
    if (vCount < 2) {
        throw std::runtime_error("Error: Highway must have at least 2 gates.");
    }

    if (all_nodes.front()->getType() != 'S') {
        throw std::runtime_error("Error: First node must be a TollExit (Svincolo).");
    }
    if (all_nodes.back()->getType() != 'S') {
        throw std::runtime_error("Error: Last node must be a TollExit (Svincolo).");
    }

    for (size_t i = 0; i < all_nodes.size() - 1; ++i) {
        double dist = all_nodes[i + 1]->getKm() - all_nodes[i]->getKm();
        if (dist <= 0) {
            throw std::runtime_error("Error: Overlapping nodes or invalid order at km " +
                                     std::to_string(all_nodes[i]->getKm()));
        }

        char typeCurrent = all_nodes[i]->getType();
        char typeNext = all_nodes[i + 1]->getType();

        if (typeCurrent != typeNext && dist < 1.0) {
            throw std::runtime_error("Error: Distance < 1km between Gate and Exit at km " +
                                     std::to_string(all_nodes[i]->getKm()));
        }
    }
}

void Highway::populateIndexedNodes() {
    indexed_gates.clear();
    indexed_exits.clear();
    for (auto& n : all_nodes) {
        if (n->getType() == 'V') indexed_gates.push_back(static_cast<Gate*>(n.get()));
        else indexed_exits.push_back(static_cast<TollExit*>(n.get()));
    }
}


// --- IMPLEMENTAZIONI MANCANTI AGGIUNTE QUI SOTTO ---

const Gate* Highway::getGate(size_t index) const {
    // Controllo opzionale sui bounds
    if (index >= indexed_gates.size()) {
        throw std::out_of_range("Gate index out of range");
    }
    return indexed_gates[index];
}

size_t Highway::getGateCount() const {
    return indexed_gates.size();
}

size_t Highway::getExitCount() const {
    return indexed_exits.size();
}

const TollExit* Highway::getExitById(size_t id) const {
    // Gli ID partono da 1, ma il vettore è indicizzato da 0
    if (id == 0 || id > indexed_exits.size()) {
        throw std::out_of_range("Exit ID out of range");
    }
    return indexed_exits[id - 1];
}

double Highway::getDistanceBetweenGates(size_t id1, size_t id2) const {
    // Si assume che id1 e id2 siano validi
    double km1 = getGate(id1 - 1)->getKm(); // id - 1 perché id partono da 1
    double km2 = getGate(id2 - 1)->getKm();
    return std::abs(km2 - km1);
}

// Implementazioni costruttori nodi
HighwayNode::HighwayNode(double km) : km_(km) {}
double HighwayNode::getKm() const { return km_; }

TollExit::TollExit(double km) : HighwayNode(km), exit_id_(0) {}
void TollExit::setId(size_t id) { exit_id_ = id; }
size_t TollExit::getId() const { return exit_id_; }
char TollExit::getType() const { return 'S'; }

Gate::Gate(double km) : HighwayNode(km), gate_id_(0) {}
void Gate::setId(size_t id) { gate_id_ = id; }
size_t Gate::getId() const { return gate_id_; }
char Gate::getType() const { return 'V'; }
