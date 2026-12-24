#include "EquipementReseau.h"

#include <cmath>
#include <iostream>
#include <stdexcept>

EquipementReseau::EquipementReseau(const std::string& serie, const std::string& marque,
                                   const std::string& modele, int annee, double prix,
                                   int nbPorts, double debitGbps, const std::string& adresseIP)
    : Equipement(serie, marque, modele, annee, prix), nbPorts(nbPorts),
      debitGbps(debitGbps), adresseIP(adresseIP) {
    if (nbPorts <= 0) {
        throw std::invalid_argument("Le nombre de ports doit etre strictement positif.");
    }
    if (!std::isfinite(debitGbps) || debitGbps <= 0.0) {
        throw std::invalid_argument("Le debit doit etre fini et strictement positif.");
    }
}

int EquipementReseau::getNbPorts() const { return nbPorts; }
double EquipementReseau::getDebitGbps() const { return debitGbps; }
const std::string& EquipementReseau::getAdresseIP() const { return adresseIP; }

std::string EquipementReseau::getCategorie() const { return "Equipement reseau"; }

double EquipementReseau::calculerCoutMaintenance() const {
    if (getEtat() == EtatEquipement::HORS_SERVICE) {
        return 0.0;
    }
    return 0.07 * getPrixAchat() + (debitGbps >= 10.0 ? 5.0 * nbPorts : 0.0);
}

void EquipementReseau::afficherInfos() const {
    Equipement::afficherInfos();
    std::cout << "  Ports : " << nbPorts << " | Debit : " << debitGbps
              << " Gbps | IP admin : " << adresseIP << '\n';
}
