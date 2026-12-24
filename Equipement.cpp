#include "Equipement.h"

#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>

int Equipement::prochainId = 1;
int Equipement::nbEquipementsActifs = 0;

namespace {
double prixValide(double prix) {
    if (!std::isfinite(prix) || prix <= 0.0) {
        throw std::invalid_argument("Le prix doit etre fini et strictement positif.");
    }
    return prix;
}
}

std::string etatToString(EtatEquipement etat) {
    switch (etat) {
        case EtatEquipement::EN_SERVICE:     return "En service";
        case EtatEquipement::EN_MAINTENANCE: return "En maintenance";
        case EtatEquipement::HORS_SERVICE:   return "Hors service";
    }
    throw std::invalid_argument("Etat inconnu.");
}

Equipement::Equipement(const std::string& serie, const std::string& marque,
                       const std::string& modele, int annee, double prix)
    : id(prochainId), numeroSerie(serie), marque(marque), modele(modele),
      anneeAcquisition(annee), prixAchat(prixValide(prix)), etat(EtatEquipement::EN_SERVICE) {
    if (numeroSerie.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Le numero de serie est obligatoire.");
    }
    if (annee < 1990) {
        throw std::invalid_argument("L'annee d'acquisition doit etre au moins 1990.");
    }
    ++prochainId;
    ++nbEquipementsActifs;
}

// La copie conserve les caracteristiques, mais recoit sa propre identite.
Equipement::Equipement(const Equipement& autre)
    : Equipement(autre.numeroSerie, autre.marque, autre.modele,
                 autre.anneeAcquisition, autre.prixAchat) {
    etat = autre.etat;
}

Equipement::~Equipement() {
    --nbEquipementsActifs;
}

int Equipement::getNbEquipementsActifs() { return nbEquipementsActifs; }
int Equipement::getId() const { return id; }
const std::string& Equipement::getNumeroSerie() const { return numeroSerie; }
const std::string& Equipement::getMarque() const { return marque; }
const std::string& Equipement::getModele() const { return modele; }
int Equipement::getAnneeAcquisition() const { return anneeAcquisition; }
double Equipement::getPrixAchat() const { return prixAchat; }
EtatEquipement Equipement::getEtat() const { return etat; }

void Equipement::setPrixAchat(double prix) {
    prixAchat = prixValide(prix);
}

void Equipement::changerEtat(EtatEquipement nouvelEtat) {
    if (etat == EtatEquipement::HORS_SERVICE) {
        throw std::logic_error("Reforme definitive : changement d'etat impossible.");
    }
    if (nouvelEtat != EtatEquipement::EN_SERVICE &&
        nouvelEtat != EtatEquipement::EN_MAINTENANCE &&
        nouvelEtat != EtatEquipement::HORS_SERVICE) {
        throw std::invalid_argument("Etat inconnu.");
    }
    etat = nouvelEtat;
}

void Equipement::afficherInfos() const {
    const auto format = std::cout.flags();
    const auto precision = std::cout.precision();
    std::cout << "[ID #" << id << "] " << getCategorie() << " | SN : " << numeroSerie
              << " | " << marque << ' ' << modele << " (" << anneeAcquisition << ")\n"
              << "  " << etatToString(etat) << std::fixed << std::setprecision(2)
              << " | Achat : " << prixAchat << " EUR"
              << " | Maintenance/an : " << calculerCoutMaintenance() << " EUR\n";
    std::cout.flags(format);
    std::cout.precision(precision);
}
