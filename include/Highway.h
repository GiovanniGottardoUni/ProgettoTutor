#ifndef HIGHWAY_H
#define HIGHWAY_H

#include <vector>
#include <string>
#include <memory>

class NodoAutostradale {
protected:
    double km_;
public:
    explicit NodoAutostradale(double km) : km_(km) {}
    virtual ~NodoAutostradale() = default;
    double getKm() const { return km_; }
    virtual char getType() const = 0;
};

class Svincolo : public NodoAutostradale {
    size_t id_svincolo_;
public:
    explicit Svincolo(double km) : NodoAutostradale(km), id_svincolo_(0) {}
    void setId(size_t id) { id_svincolo_ = id; }
    size_t getId() const { return id_svincolo_; }
    char getType() const override { return 'S'; }
};

class Varco : public NodoAutostradale {
    size_t id_varco_;
public:
    explicit Varco(double km) : NodoAutostradale(km), id_varco_(0) {}
    void setId(size_t id) { id_varco_ = id; }
    size_t getId() const { return id_varco_; }
    char getType() const override { return 'V'; }
};

class Autostrada {
    std::vector<std::unique_ptr<NodoAutostradale>> tutti_nodi;
    std::vector<Varco*> varchi_indicizzati;
    std::vector<Svincolo*> svincoli_indicizzati;

public:
    explicit Autostrada(const std::string& path);
    double getDistanzaTraVarchi(size_t id1, size_t id2) const;
    const Varco* getVarco(size_t index) const { return varchi_indicizzati[index]; }
    size_t getNumeroVarchi() const { return varchi_indicizzati.size(); }
    size_t getNumeroSvincoli() const { return svincoli_indicizzati.size(); }
    const Svincolo* getSvincoloById(size_t id) const { return svincoli_indicizzati[id-1]; }
    void stampaMappa() const;

private:
    void leggiFile(const std::string& path);
    void ordinaNodi();
    void assegnaID();
    void validaStruttura();
    void popolaVarchiIndicizzati();
};
#endif