#pragma once

#include "Equipement.h"

class PosteTravail : public Equipement {
private:
    std::string os;
    int ramGo;
    std::string utilisateur;

public:
    PosteTravail(const std::string& serie, const std::string& marque,
                 const std::string& modele, int annee, double prix,
                 const std::string& os, int ramGo,
                 const std::string& utilisateur = "Non affecte");

    const std::string& getOs() const;
    int getRamGo() const;
    const std::string& getUtilisateur() const;
    void affecterUtilisateur(const std::string& nom);

    std::string getCategorie() const override;
    double calculerCoutMaintenance() const override;
    void afficherInfos() const override;
};
