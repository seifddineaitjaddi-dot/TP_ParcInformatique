#pragma once

#include "Equipement.h"

class Serveur : public Equipement {
private:
    int nbCoeurs;
    double stockageTo;
    bool estVirtualise;

public:
    Serveur(const std::string& serie, const std::string& marque,
            const std::string& modele, int annee, double prix,
            int nbCoeurs, double stockageTo, bool estVirtualise);

    int getNbCoeurs() const;
    double getStockageTo() const;
    bool getEstVirtualise() const;

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};
