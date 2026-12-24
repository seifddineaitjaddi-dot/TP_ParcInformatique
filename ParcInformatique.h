#pragma once

#include "Equipement.h"

#include <cstddef>
#include <memory>
#include <vector>

class ParcInformatique {
private:
    std::vector<std::unique_ptr<Equipement>> equipements;

public:
    bool ajouterEquipement(std::unique_ptr<Equipement> equipement);
    bool supprimerEquipement(int id);
    std::size_t getNombreEquipements() const;

    // Pointeurs empruntes : valides jusqu'au retrait de l'objet ou a la fin du parc.
    Equipement* rechercherParId(int id) const;
    Equipement* rechercherParNumeroSerie(const std::string& sn) const;

    void afficherInventaire() const;
    void afficherParEtat(EtatEquipement etat) const;
    double calculerCoutTotalAcquisition() const;
    double calculerCoutTotalMaintenance() const;
};
