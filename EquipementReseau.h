#pragma once

#include "Equipement.h"

class EquipementReseau : public Equipement {
private:
    int nbPorts;
    double debitGbps;
    std::string adresseIP;

public:
    EquipementReseau(const std::string& serie, const std::string& marque,
                     const std::string& modele, int annee, double prix,
                     int nbPorts, double debitGbps, const std::string& adresseIP);

    int getNbPorts() const;
    double getDebitGbps() const;
    const std::string& getAdresseIP() const;

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};
