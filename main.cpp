#include "EquipementReseau.h"
#include "ParcInformatique.h"
#include "PosteTravail.h"
#include "Serveur.h"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
using Etat = EtatEquipement;

void afficherBilan(const ParcInformatique& parc) {
    std::cout << "\n=== BILAN DU PARC ===\n"
              << "  Equipements dans le parc       " << parc.getNombreEquipements() << '\n'
              << "  Objets actifs en memoire       " << Equipement::getNbEquipementsActifs() << '\n'
              << std::fixed << std::setprecision(2)
              << "  Cout total d'acquisition       " << parc.calculerCoutTotalAcquisition() << " EUR\n"
              << "  Maintenance annuelle           " << parc.calculerCoutTotalMaintenance() << " EUR\n"
              << std::defaultfloat << std::setprecision(6);
}

void chargerExemple(ParcInformatique& parc) {
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-24-001", "Dell", "Latitude 5540", 2024, 1400, "Ubuntu 24.04 LTS", 64));
    parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "LEN-25-002", "Lenovo", "ThinkPad E14", 2025, 1000, "Windows 11 Pro", 32, "S. Amrani"));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "HPE-23-104", "HPE", "ProLiant DL380", 2023, 6500, 32, 8, true));
    parc.ajouterEquipement(std::make_unique<Serveur>(
        "DELL-22-008", "Dell", "PowerEdge R350", 2022, 3000, 8, 4, false));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "CSCO-SW-09", "Cisco", "Catalyst 9300", 2022, 2200, 48, 10, "192.168.10.1"));
    parc.ajouterEquipement(std::make_unique<EquipementReseau>(
        "NET-SW-24", "Netgear", "GS724T", 2024, 400, 24, 1, "192.168.10.2"));
}

// Les controles restent actifs meme lors d'une compilation en mode Release.
void verifier(bool condition, const std::string& test) {
    if (!condition) {
        throw std::runtime_error("Echec du test : " + test);
    }
    std::cout << "[OK] " << test << '\n';
}

bool proche(double valeur, double attendu) {
    return std::abs(valeur - attendu) < 0.000001;
}

void demonstration() {
    std::cout << "\n=== TP 4 | GESTION D'UN PARC INFORMATIQUE ===\n";
    ParcInformatique parc;
    chargerExemple(parc);
    verifier(parc.getNombreEquipements() == 6 && Equipement::getNbEquipementsActifs() == 6,
             "Ajout de 2 postes, 2 serveurs et 2 equipements reseau");
    verifier(proche(parc.calculerCoutTotalMaintenance(), 1757), "Maintenance initiale : 1757 EUR");

    const bool ajoute = parc.ajouterEquipement(std::make_unique<PosteTravail>(
        "DELL-24-001", "Dell", "Latitude 5540", 2024, 1400, "Ubuntu", 64));
    verifier(!ajoute && parc.getNombreEquipements() == 6 && Equipement::getNbEquipementsActifs() == 6,
             "Doublon DELL-24-001 refuse et objet temporaire libere");

    auto* premier = parc.rechercherParNumeroSerie("DELL-24-001");
    auto* serveur = parc.rechercherParNumeroSerie("HPE-23-104");
    auto* reseau = parc.rechercherParNumeroSerie("CSCO-SW-09");
    verifier(premier && serveur && reseau, "Recherche par numero de serie");
    auto* poste = dynamic_cast<PosteTravail*>(parc.rechercherParId(premier->getId()));
    verifier(poste && poste->getUtilisateur() == "Non affecte", "Poste libre retrouve par ID");
    poste->affecterUtilisateur("M. Ben Abdellah");
    verifier(poste->getUtilisateur() == "M. Ben Abdellah", "Utilisateur affecte au poste Dell");

    serveur->changerEtat(Etat::EN_MAINTENANCE);
    verifier(serveur->getEtat() == Etat::EN_MAINTENANCE &&
             proche(serveur->calculerCoutMaintenance(), 890), "Serveur HPE en maintenance : 890 EUR");
    verifier(proche(reseau->calculerCoutMaintenance(), 394), "Switch Cisco avant reforme : 394 EUR");
    reseau->changerEtat(Etat::HORS_SERVICE);
    verifier(proche(reseau->calculerCoutMaintenance(), 0), "Switch Cisco hors service : 0 EUR");

    parc.afficherInventaire();
    parc.afficherParEtat(Etat::EN_SERVICE);
    afficherBilan(parc);
    verifier(proche(parc.calculerCoutTotalAcquisition(), 14500) &&
             proche(parc.calculerCoutTotalMaintenance(), 1363), "Bilan avant suppression");

    const auto* aSupprimer = parc.rechercherParNumeroSerie("LEN-25-002");
    verifier(aSupprimer != nullptr, "Poste Lenovo retrouve");
    const int id = aSupprimer->getId();  // Conserver l'ID, pas le pointeur apres erase.
    verifier(parc.supprimerEquipement(id) && !parc.rechercherParId(id) &&
             !parc.rechercherParNumeroSerie("LEN-25-002"), "Poste Lenovo supprime par ID");
    afficherBilan(parc);
    verifier(parc.getNombreEquipements() == 5 && Equipement::getNbEquipementsActifs() == 5 &&
             proche(parc.calculerCoutTotalAcquisition(), 13500) &&
             proche(parc.calculerCoutTotalMaintenance(), 1313), "Bilan apres suppression");
    verifier(!parc.supprimerEquipement(id), "Seconde suppression refusee");
}

template<class Erreur, class Action>
void verifierRefus(const std::string& test, Action action) {
    try {
        action();
    } catch (const Erreur&) {
        verifier(true, test);
        return;
    }
    throw std::runtime_error("Operation acceptee a tort : " + test);
}

void testerCycleDeVie() {
    std::cout << "\n=== CYCLE DE VIE ET CHANGEMENTS D'ETAT ===\n"
              << "Avant le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    {
        PosteTravail poste("PC-01", "HP", "ProBook", 2021, 1000, "Linux", 32);
        auto serveur = std::make_unique<Serveur>("SRV-01", "HPE", "DL360", 2020, 2000, 16, 2, false);
        poste.afficherInfos();
        serveur->afficherInfos();
        verifier(poste.getEtat() == Etat::EN_SERVICE && serveur->getEtat() == Etat::EN_SERVICE,
                 "Etat initial en service");
        poste.changerEtat(Etat::EN_MAINTENANCE);
        PosteTravail copie(poste);
        std::cout << "Dans le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
        verifier(Equipement::getNbEquipementsActifs() == 3 && copie.getId() > serveur->getId() &&
                 serveur->getId() > poste.getId() && copie.getNumeroSerie() == poste.getNumeroSerie() &&
                 copie.getEtat() == Etat::EN_MAINTENANCE, "Copie avec ID distinct et etat conserve");
        copie.changerEtat(Etat::EN_SERVICE);
        verifier(poste.getEtat() == Etat::EN_MAINTENANCE && copie.getEtat() == Etat::EN_SERVICE,
                 "Retour en service autorise apres maintenance, copie independante");
        poste.changerEtat(Etat::HORS_SERVICE);
        verifierRefus<std::logic_error>("Reactivation apres reforme refusee",
            [&] { poste.changerEtat(Etat::EN_SERVICE); });
        verifierRefus<std::logic_error>("Maintenance apres reforme refusee",
            [&] { poste.changerEtat(Etat::EN_MAINTENANCE); });
        verifier(proche(copie.calculerCoutMaintenance(), 50), "32 Go : pas de supplement");
        verifier(proche(serveur->calculerCoutMaintenance(), 200), "16 coeurs : pas de supplement");
        serveur->changerEtat(Etat::HORS_SERVICE);
        verifier(proche(poste.calculerCoutMaintenance(), 0) &&
                 proche(serveur->calculerCoutMaintenance(), 0), "Poste et serveur reformes : 0 EUR");
    }
    std::cout << "Apres le bloc : " << Equipement::getNbEquipementsActifs() << '\n';
    verifier(Equipement::getNbEquipementsActifs() == 0, "Destruction des trois objets");
}

void testerLimites() {
    std::cout << "\n=== CAS LIMITES ===\n";
    ParcInformatique vide;
    verifier(!vide.ajouterEquipement(nullptr) && !vide.rechercherParId(1) &&
             !vide.rechercherParNumeroSerie("inconnu") && !vide.supprimerEquipement(1) &&
             vide.calculerCoutTotalMaintenance() == 0 && vide.calculerCoutTotalAcquisition() == 0,
             "Parc vide, pointeur nul et recherches sans resultat");

    using Invalide = std::invalid_argument;
    verifierRefus<Invalide>("Serie vide refusee",
        [] { PosteTravail("", "HP", "PC", 2024, 500, "Linux", 8); });
    verifierRefus<Invalide>("Annee 1989 refusee",
        [] { PosteTravail("A", "HP", "PC", 1989, 500, "Linux", 8); });
    verifierRefus<Invalide>("Prix nul refuse",
        [] { PosteTravail("B", "HP", "PC", 2024, 0, "Linux", 8); });
    verifierRefus<Invalide>("RAM nulle refusee",
        [] { PosteTravail("C", "HP", "PC", 2024, 500, "Linux", 0); });
    verifierRefus<Invalide>("Nombre de coeurs nul refuse",
        [] { Serveur("D", "HPE", "DL380", 2024, 1000, 0, 8, true); });
    verifierRefus<Invalide>("Stockage negatif refuse",
        [] { Serveur("E", "HPE", "DL380", 2024, 1000, 8, -1, true); });
    verifierRefus<Invalide>("Nombre de ports nul refuse",
        [] { EquipementReseau("F", "Cisco", "SW", 2024, 1000, 0, 10, "10.0.0.1"); });
    verifierRefus<Invalide>("Debit nul refuse",
        [] { EquipementReseau("G", "Cisco", "SW", 2024, 1000, 8, 0, "10.0.0.1"); });
    verifier(Equipement::getNbEquipementsActifs() == 0, "Compteur intact apres les refus");

    PosteTravail pc("P", "IBM", "PS/2", 1990, 1000, "DOS", 33);
    verifierRefus<Invalide>("Modification vers un prix negatif refusee",
        [&] { pc.setPrixAchat(-100); });
    verifier(pc.getPrixAchat() == 1000 && proche(pc.calculerCoutMaintenance(), 75),
             "Annee 1990 acceptee, prix conserve et majoration a 33 Go");
    Serveur srv("S", "HPE", "DL380", 2024, 1000, 17, 4, true);
    verifier(proche(srv.calculerCoutMaintenance(), 115), "17 coeurs : un seul coeur majore");
    EquipementReseau lent("R1", "Cisco", "SW", 2024, 1000, 8, 9.99, "10.0.0.1");
    EquipementReseau rapide("R2", "Cisco", "SW", 2024, 1000, 8, 10, "10.0.0.2");
    verifier(proche(lent.calculerCoutMaintenance(), 70) &&
             proche(rapide.calculerCoutMaintenance(), 110), "Seuil de 10 Gbps inclus");
}

void lancerTests(bool complets) {
    demonstration();
    verifier(Equipement::getNbEquipementsActifs() == 0, "Parc detruit, compteur a zero");
    if (complets) {
        testerCycleDeVie();
        testerLimites();
        verifier(Equipement::getNbEquipementsActifs() == 0, "Compteur final a zero");
    }
    std::cout << "\nTous les controles ont reussi.\n";
}

// Lire des lignes entieres permet de conserver les espaces dans les noms.
struct FinDeSaisie {};

std::string lireTexte(const std::string& invite, bool facultatif = false) {
    while (true) {
        std::cout << invite;
        std::string texte;
        if (!std::getline(std::cin, texte)) {
            throw FinDeSaisie{};
        }
        const auto debut = texte.find_first_not_of(" \t\r");
        if (debut != std::string::npos) {
            return texte.substr(debut, texte.find_last_not_of(" \t\r") - debut + 1);
        }
        if (facultatif) {
            return "";
        }
        std::cout << "Ce champ est obligatoire.\n";
    }
}

template<class T>
T lireNombre(const std::string& invite) {
    while (true) {
        std::string ligne = lireTexte(invite);
        std::replace(ligne.begin(), ligne.end(), ',', '.');
        std::istringstream entree(ligne);
        T valeur;
        char reste;
        if ((entree >> valeur) && !(entree >> reste) && std::isfinite(valeur)) {
            return valeur;
        }
        std::cout << "Nombre invalide. Recommencez.\n";
    }
}

int lireChoix(const std::string& invite, int min, int max) {
    while (true) {
        const int choix = lireNombre<int>(invite);
        if (choix >= min && choix <= max) {
            return choix;
        }
        std::cout << "Choisissez un nombre entre " << min << " et " << max << ".\n";
    }
}

Etat lireEtat() {
    const int choix = lireChoix("1. En service   2. En maintenance   3. Hors service > ", 1, 3);
    if (choix == 1) return Etat::EN_SERVICE;
    if (choix == 2) return Etat::EN_MAINTENANCE;
    return Etat::HORS_SERVICE;
}

void saisirEquipement(ParcInformatique& parc) {
    const int type = lireChoix("1. Poste   2. Serveur   3. Reseau > ", 1, 3);
    const auto serie = lireTexte("Numero de serie : ");
    if (parc.rechercherParNumeroSerie(serie)) {
        std::cout << "Ce numero de serie est deja utilise.\n";
        return;
    }
    const auto marque = lireTexte("Marque : ");
    const auto modele = lireTexte("Modele : ");
    const int annee = lireNombre<int>("Annee d'acquisition : ");
    const double prix = lireNombre<double>("Prix d'achat (EUR) : ");

    std::unique_ptr<Equipement> materiel;
    if (type == 1) {
        const auto os = lireTexte("Systeme d'exploitation : ");
        const int ram = lireNombre<int>("RAM (Go) : ");
        auto poste = std::make_unique<PosteTravail>(serie, marque, modele, annee, prix, os, ram);
        poste->affecterUtilisateur(lireTexte("Utilisateur (Entree si libre) : ", true));
        materiel = std::move(poste);
    } else if (type == 2) {
        const int coeurs = lireNombre<int>("Nombre de coeurs : ");
        const double stockage = lireNombre<double>("Stockage (To) : ");
        const bool virtuel = lireChoix("Virtualise ? 1. Oui   2. Non > ", 1, 2) == 1;
        materiel = std::make_unique<Serveur>(serie, marque, modele, annee, prix,
                                             coeurs, stockage, virtuel);
    } else {
        const int ports = lireNombre<int>("Nombre de ports : ");
        const double debit = lireNombre<double>("Debit (Gbps) : ");
        const auto ip = lireTexte("IP d'administration : ");
        materiel = std::make_unique<EquipementReseau>(serie, marque, modele, annee, prix,
                                                      ports, debit, ip);
    }
    const int id = materiel->getId();
    if (parc.ajouterEquipement(std::move(materiel))) {
        std::cout << "Equipement ajoute avec l'ID #" << id << ".\n";
    }
}

void gererParc(bool exemple) {
    ParcInformatique parc;
    if (exemple) {
        chargerExemple(parc);
        parc.afficherInventaire();
    }
    std::cout << "\nLes modifications sont conservees pendant cette session.\n";
    while (true) {
        std::cout << "\n=== PARC | " << parc.getNombreEquipements() << " equipement(s) ===\n"
                  << "  1. Inventaire complet       2. Filtrer par etat\n"
                  << "  3. Rechercher par ID        4. Rechercher par serie\n"
                  << "  5. Ajouter                  6. Changer l'etat\n"
                  << "  7. Affecter un poste        8. Supprimer\n"
                  << "  9. Bilan financier          0. Fermer ce parc\n";
        const int choix = lireChoix("Choix > ", 0, 9);
        try {
            if (choix == 0) return;
            if (choix == 1) { parc.afficherInventaire(); continue; }
            if (choix == 2) { parc.afficherParEtat(lireEtat()); continue; }
            if (choix == 5) { saisirEquipement(parc); continue; }
            if (choix == 9) { afficherBilan(parc); continue; }

            Equipement* cible = choix == 4
                ? parc.rechercherParNumeroSerie(lireTexte("Numero de serie : "))
                : parc.rechercherParId(lireNombre<int>("ID : "));
            if (!cible) {
                std::cout << "Equipement introuvable.\n";
                continue;
            }
            cible->afficherInfos();
            if (choix == 6) {
                const Etat etat = lireEtat();
                if (etat == Etat::HORS_SERVICE &&
                    lireChoix("Reforme definitive. 1. Confirmer   0. Annuler > ", 0, 1) == 0) {
                    continue;
                }
                cible->changerEtat(etat);
                cible->afficherInfos();
            } else if (choix == 7) {
                if (auto* poste = dynamic_cast<PosteTravail*>(cible)) {
                    poste->affecterUtilisateur(lireTexte("Nom (Entree pour liberer le poste) : ", true));
                    poste->afficherInfos();
                } else {
                    std::cout << "Seul un poste de travail peut etre affecte.\n";
                }
            } else if (choix == 8 && lireChoix("1. Supprimer   0. Annuler > ", 0, 1) == 1) {
                parc.supprimerEquipement(cible->getId());
                std::cout << "Equipement supprime.\n";
            }
        } catch (const std::logic_error& erreur) {
            std::cout << "Operation refusee. " << erreur.what() << '\n';
        }
    }
}
} // namespace

int main(int argc, char* argv[]) {
    try {
        if (argc > 1) {
            const std::string mode = argv[1];
            if (argc != 2 || (mode != "--demo" && mode != "--tests")) {
                std::cerr << "Utilisation : gestion_parc [--demo | --tests]\n";
                return 1;
            }
            lancerTests(mode == "--tests");
            return 0;
        }
        while (true) {
            std::cout << "\n=== TP 4 | PARC INFORMATIQUE ===\n"
                      << "  1. Demonstration du TP\n"
                      << "  2. Gerer les six equipements d'exemple\n"
                      << "  3. Commencer avec un parc vide\n"
                      << "  4. Lancer tous les tests\n"
                      << "  0. Quitter\n";
            switch (lireChoix("Choix > ", 0, 4)) {
                case 1: lancerTests(false); break;
                case 2: gererParc(true); break;
                case 3: gererParc(false); break;
                case 4: lancerTests(true); break;
                case 0: return 0;
            }
        }
    } catch (const FinDeSaisie&) {
        return 0;
    } catch (const std::exception& erreur) {
        std::cerr << erreur.what() << '\n';
        return 1;
    }
}
