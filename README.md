# TP 4 · Parc informatique

**Démarrage sous Windows**  
Dans le dossier installé sur le PC, double-cliquer sur **gestion_parc.exe**. Pour consulter ou modifier le code, ouvrir **TP_ParcInformatique.cbp** dans Code::Blocks et utiliser **F9** pour compiler et exécuter. L’archive contient les sources et les documents, sans binaire.

| Choix | Action |
| --- | --- |
| 1 | Voir le scénario du TP avec les inventaires et les bilans avant et après suppression. |
| 2 | Gérer six appareils d’exemple. |
| 3 | Créer un parc vide et saisir ses propres appareils. |
| 4 | Exécuter la démonstration et les tests complémentaires. |
| 0 | Revenir à l’accueil ou quitter depuis l’accueil. |

Le parc reste en mémoire jusqu’au retour à l’accueil. Une nouvelle session crée un nouveau parc. Les identifiants continuent à augmenter jusqu’à la fermeture du programme. Le point et la virgule sont acceptés pour les nombres décimaux. Les montants sont en euros.

## Compilation avec G++ et PowerShell

Ouvrir le terminal dans le dossier des sources. Ces commandes génèrent l’exécutable puis lancent les tests.

```powershell
g++ -std=c++17 -Wall -Wextra -Wpedantic -static Equipement.cpp PosteTravail.cpp Serveur.cpp EquipementReseau.cpp ParcInformatique.cpp main.cpp -o gestion_parc.exe
.\gestion_parc.exe --tests
```

Pour ouvrir le menu, exécuter `.\gestion_parc.exe`. Pour lancer uniquement le scénario du TP, utiliser `.\gestion_parc.exe --demo`.

Avec GNU Make, les cibles disponibles sont `make`, `make demo`, `make test` et `make clean`. Sous Windows, utiliser `mingw32-make` à la place de `make` si c’est le nom installé. La cible `clean` supprime aussi le binaire de compilation situé à la racine.

## Documents

- [Compte rendu et réponses aux questions](Rapport_TP.md)
- [Schéma des classes](conception.txt)
- [Sortie du programme en mode tests](Traces_execution.txt)
