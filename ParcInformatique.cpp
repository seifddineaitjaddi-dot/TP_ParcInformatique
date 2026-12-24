#include "ParcInformatique.h"

#include <iostream>
#include <utility>

bool ParcInformatique::ajouterEquipement(std::unique_ptr<Equipement> equipement) {
    if (!equipement || rechercherParNumeroSerie(equipement->getNumeroSerie())) {
        return false;
    }
    equipements.push_back(std::move(equipement));
    return true;
}

bool ParcInformatique::supprimerEquipement(int id) {
    for (auto it = equipements.begin(); it != equipements.end(); ++it) {
        if ((*it)->getId() == id) {
            equipements.erase(it);  // Le unique_ptr detruit aussi l'objet pointe.
            return true;
        }
    }
    return false;
}

std::size_t ParcInformatique::getNombreEquipements() const {
    return equipements.size();
}

Equipement* ParcInformatique::rechercherParId(int id) const {
    for (const auto& equipement : equipements) {
        if (equipement->getId() == id) {
            return equipement.get();
        }
    }
    return nullptr;
}

Equipement* ParcInformatique::rechercherParNumeroSerie(const std::string& sn) const {
    for (const auto& equipement : equipements) {
        if (equipement->getNumeroSerie() == sn) {
            return equipement.get();
        }
    }
    return nullptr;
}

void ParcInformatique::afficherInventaire() const {
    std::cout << "\n=== INVENTAIRE COMPLET DU PARC INFORMATIQUE ===\n";
    if (equipements.empty()) {
        std::cout << "Le parc est vide.\n";
    }
    for (const auto& equipement : equipements) {
        equipement->afficherInfos();
        std::cout << '\n';
    }
}

void ParcInformatique::afficherParEtat(EtatEquipement etat) const {
    std::cout << "\n=== INVENTAIRE FILTRE | " << etatToString(etat) << " ===\n";
    bool trouve = false;
    for (const auto& equipement : equipements) {
        if (equipement->getEtat() == etat) {
            equipement->afficherInfos();
            std::cout << '\n';
            trouve = true;
        }
    }
    if (!trouve) {
        std::cout << "Aucun equipement dans cet etat.\n";
    }
}

double ParcInformatique::calculerCoutTotalAcquisition() const {
    double total = 0.0;
    for (const auto& equipement : equipements) {
        total += equipement->getPrixAchat();
    }
    return total;
}

double ParcInformatique::calculerCoutTotalMaintenance() const {
    double total = 0.0;
    for (const auto& equipement : equipements) {
        total += equipement->calculerCoutMaintenance();
    }
    return total;
}
