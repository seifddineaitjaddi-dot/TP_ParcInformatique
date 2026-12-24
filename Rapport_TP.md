# TP 4 · Gestion d’un parc informatique

**ISMAGI · CI 1 · Programmation C avancée et complexité · 2026–2027**  
Compte rendu de conception et de validation en C++17

Le parc d’essai comprend six équipements. La mise hors service du commutateur Cisco réduit la maintenance annuelle de **1 757 € à 1 363 €**. Le montant des achats reste à **14 500 €** tant que l’appareil figure dans l’inventaire. Sa réforme et sa suppression sont donc deux opérations distinctes.

## 1. Analyse du problème et modélisation

### 1.1. Comment représenter le parc en C modulaire ?

**a) Représentation.** Dans `equipement.h`, une structure regrouperait l’identité, le prix et l’état de chaque appareil. Une énumération préciserait la catégorie et une `union` contiendrait les données du poste, du serveur ou du matériel réseau. Dans `equipement.c`, chaque traitement devrait lire le champ correspondant à la catégorie. Un mauvais choix pourrait conduire à interpréter des octets comme un pointeur invalide. Des structures distinctes éviteraient cette union, mais un tableau hétérogène de `void*` exigerait des conversions et des règles de destruction explicites.

**b) Calcul de la maintenance.** La fonction C testerait d’abord l’état hors service, puis utiliserait un `switch` sur la catégorie. Ajouter un onduleur obligerait à compléter l’énumération, les données spécifiques et les branches de calcul, d’affichage et éventuellement de libération. Une table de pointeurs de fonctions en C permettrait aussi de répartir ces opérations, au prix d’une gestion manuelle.

**c) Protection de l’état.** Avec une structure C publique, le programme appelant peut réécrire directement le champ `etat`. Un type opaque en C permet de restreindre cet accès. Dans le projet C++, le compilateur interdit l’accès direct à l’attribut privé. La méthode `changerEtat` vérifie chaque transition avant de modifier la valeur.

### 1.2. Classes et responsabilités

| Classe | Données | Responsabilités |
| --- | --- | --- |
| `Equipement` | ID, série, marque, modèle, année, prix, état, deux compteurs statiques | Contrôler les valeurs, gérer l’identité, changer l’état, afficher la partie commune et définir l’interface de calcul. |
| `PosteTravail` | OS, RAM en Go, utilisateur | Affecter ou libérer un poste et appliquer le supplément lié à la RAM. |
| `Serveur` | Cœurs CPU, stockage en To, virtualisation | Afficher la configuration et calculer le supplément par cœur. |
| `EquipementReseau` | Ports, débit en Gbps, IP d’administration | Afficher les paramètres réseau et calculer le supplément par port. |
| `ParcInformatique` | `vector<unique_ptr<Equipement>>` | Refuser les séries en double, ajouter, chercher, retirer, filtrer et totaliser les coûts. |

### 1.3. Schéma de classes

```text
ParcInformatique  1  ◆──────────── 0..*  Equipement (abstraite)
                                                △
                                                │
                         ┌──────────────────────┼────────────────────┐
                         │                      │                    │
                    PosteTravail             Serveur        EquipementReseau
```

Le losange marque la composition. Le parc possède les objets qu’il a acceptés et les détruit à leur retrait. Le triangle pointe vers la classe mère des trois spécialisations publiques. Chaque spécialisation redéfinit `getCategorie`, `calculerCoutMaintenance` et `afficherInfos`.

## 2. Encapsulation et invariants

### 2.1. Les trois états

| État courant | Transitions possibles | Maintenance |
| --- | --- | --- |
| `EN_SERVICE` à la création | Maintenance ou réforme | Tarif de la catégorie |
| `EN_MAINTENANCE` | Remise en service ou réforme | Tarif de la catégorie |
| `HORS_SERVICE` | Aucune | 0 € |

`etatToString` traduit les valeurs en libellés français. Une opération sur un appareil déjà réformé lève `std::logic_error` et conserve l’état précédent.

### 2.2. Accès et validation

Tous les accesseurs d’instance sont `const`. Une lecture ne modifie aucun attribut et reste possible sur un objet constant. Les chaînes sont retournées par référence constante afin d’éviter une copie et d’empêcher leur modification par cet accès. Un membre statique comme `getNbEquipementsActifs` n’a pas de pointeur `this`.

Le constructeur refuse une série vide ou composée uniquement d’espaces, une année antérieure à 1990 et un prix nul, négatif ou non fini. `setPrixAchat` applique le même contrôle avant l’affectation. En cas d’échec, il lève `std::invalid_argument` et laisse l’ancien prix intact.

### 2.3. Pourquoi aucun `setId` ?

Deux équipements vivants doivent avoir des identifiants distincts. Si un client pouvait copier l’ID d’un autre objet, une suppression par ID deviendrait ambiguë. L’identifiant est donc constant et attribué par le constructeur. Le numéro de série est également constant pour préserver le contrôle d’unicité effectué à l’ajout. La comparaison des séries tient compte de la casse.

## 3. Construction, copie et destruction

`prochainId` commence à 1 et ne recule jamais. `nbEquipementsActifs` commence à zéro, augmente à chaque construction réussie de la partie de base et diminue à sa destruction. Il compte les objets vivants en mémoire, y compris ceux qui sont hors service. Une série refusée à l’ajout peut laisser un trou dans les ID, car le candidat a déjà été construit.

La copie reprend les caractéristiques et l’état de la source avec un nouvel ID. Elle conserve sa série et ne peut donc pas rejoindre le même parc tant que l’original y figure. L’opérateur d’affectation est supprimé pour protéger l’identité.

### 3.4. Initialiser ou affecter

La liste d’initialisation construit chaque membre directement avec sa valeur. Une affectation dans le corps intervient plus tard. Une chaîne aurait déjà subi une construction par défaut, puis recevrait sa nouvelle valeur. Deux cas imposent ici une initialisation avant le corps du constructeur.

1. Le membre `const int id` sans initialiseur dans la déclaration doit recevoir sa valeur lors de sa création.
2. Une classe dérivée doit appeler explicitement le constructeur de `Equipement`, car cette base ne possède aucun constructeur par défaut.

Le test de durée de vie crée un poste local, un serveur géré par `unique_ptr` et une copie du poste. Le compteur passe de **0 à 3 puis revient à 0** à la sortie du bloc.

## 4. Héritage et maintenance

Les constructeurs dérivés appellent d’abord celui de la base. Chaque classe vérifie ensuite la stricte positivité de ses capacités. Pour afficher une fiche, elle appelle `Equipement::afficherInfos()` puis complète la fiche avec ses propres données.

| Catégorie | Coût annuel pour un équipement non réformé | Exemple du scénario |
| --- | --- | --- |
| Poste | 5 % du prix, plus 25 € si RAM > 32 Go | 1 400 × 0,05 + 25 = **95 €** |
| Serveur | 10 % du prix, plus 15 € par cœur au-delà de 16 | 6 500 × 0,10 + 16 × 15 = **890 €** |
| Réseau | 7 % du prix, plus 5 € par port si débit ≥ 10 Gbps | 2 200 × 0,07 + 48 × 5 = **394 €** |

Les prix et les suppléments sont en euros, conformément aux formules de la section 5 du sujet. L’exemple indicatif en DH ne donne aucun taux de conversion et ses totaux ne correspondent pas aux prix affichés.

### 4.4. Rôle de `protected`

Un membre protégé est accessible à la classe et à ses dérivées dans le cadre de l’héritage. Si l’état était protégé, une classe dérivée pourrait réactiver un appareil par affectation directe. Les attributs restent donc privés. Les classes filles disposent de constructeurs protégés et d’accesseurs publics en lecture, ce qui permet de centraliser les contrôles.

## 5. Polymorphisme et gestion du parc

### 5.1 et 5.2. Classe abstraite et destruction virtuelle

Les deux méthodes virtuelles pures `getCategorie()` et `calculerCoutMaintenance()` rendent `Equipement` abstraite. Le parc appelle ces méthodes à travers un pointeur de base. Le type réel de l’objet détermine la version exécutée.

En C++17, détruire un `Serveur` par `delete` sur un `Equipement*` sans destructeur de base virtuel entraîne un **comportement indéfini**. Le destructeur dérivé peut être omis et ses ressources peuvent rester allouées. Le destructeur virtuel garantit l’appel du destructeur dérivé, puis celui de la base. Cette règle s’applique également à la destruction par `unique_ptr<Equipement>`.

### 5.3. Propriété et recherche

Le parc reçoit la propriété d’un objet par `std::unique_ptr`. Il refuse un pointeur nul et toute série déjà présente. Si l’ajout échoue, le pointeur local libère le candidat. Une recherche renvoie un pointeur emprunté ou `nullptr`. Il ne faut ni le détruire ni le réutiliser après la suppression de l’objet. Pour affecter un utilisateur, le programme vérifie avec `dynamic_cast` que le résultat est bien un poste.

### 5.4. Ajout d’une imprimante réseau

Une classe `ImprimanteReseau` dériverait de `Equipement` et fournirait ses méthodes de catégorie, de calcul et d’affichage. Le menu aurait une option de saisie supplémentaire et les tests couvriraient son tarif. **Aucune méthode de `ParcInformatique` ne changerait.** Le gestionnaire utilise déjà l’interface commune pour toute sa collection.

## 6. Validation et complexité

### 6.1. Scénario reproductible

Le mode `--tests` exécute 39 contrôles. Le détail figure dans [les traces d’exécution](Traces_execution.txt). Les tests utilisent une tolérance de 0,000001 € sur les calculs en `double`. L’affichage des montants est arrondi à deux décimales.

| Étape | Objets du parc | Achat | Maintenance annuelle |
| --- | ---: | ---: | ---: |
| Chargement de deux appareils par catégorie | 6 | 14 500 € | 1 757 € |
| Rejet du doublon, affectation du Dell, maintenance du HPE et réforme du Cisco | 6 | 14 500 € | 1 363 € |
| Suppression du poste Lenovo | 5 | 13 500 € | 1 313 € |

La première baisse est de 394 €, soit le tarif du Cisco. Le serveur HPE en maintenance conserve son tarif de 890 €. La seconde baisse correspond aux 50 € annuels du poste Lenovo. L’inventaire filtré avant suppression affiche quatre équipements en service, les ID 1, 2, 4 et 6 lors d’un lancement neuf.

Les tests complémentaires couvrent les limites de 32 et 33 Go, 16 et 17 cœurs, 9,99 et 10 Gbps, ainsi que les années 1989 et 1990. Ils vérifient aussi les données invalides, les recherches infructueuses, la double suppression, la copie et l’impossibilité de réactiver un objet réformé.

### 6.2. Coût des opérations

Pour *n* équipements et des chaînes de taille bornée, le stockage du parc est en **O(n)**. Les parcours itératifs utilisent un espace auxiliaire constant, hors réallocation du vecteur et production de l’affichage.

| Opération sur le vecteur | Pire cas | Justification |
| --- | --- | --- |
| Ajouter | O(n) | Recherche préalable d’un doublon, puis insertion amortie en O(1). Une réallocation peut déplacer n pointeurs. |
| Chercher par ID ou série | O(n) | Un élément absent impose de lire tout le vecteur. |
| Supprimer par ID | O(n) | La recherche est suivie du décalage des pointeurs placés après la position supprimée. |
| Afficher, filtrer ou calculer les totaux | O(n) | Chaque élément est examiné une fois. |

Si la longueur maximale d’une série vaut *L* et varie, la comparaison des séries porte le pire cas de la recherche par série et du contrôle d’unicité à O(nL).

**Parc de 500 000 équipements.** Si les recherches par ID dominent, une `std::unordered_map<int, std::unique_ptr<Equipement>>` indexée par ID offre O(1) en moyenne et O(n) au pire en cas de collisions. Un second index par série permettrait d’accélérer le contrôle des doublons à condition de le maintenir synchronisé lors des ajouts et retraits.

**Appels virtuels.** Sur une implémentation classique, la sélection de la méthode par table virtuelle prend un temps constant. Répéter cette opération pour les *n* équipements entraîne un coût linéaire. Dans ce TP, chaque formule de maintenance prend aussi un temps constant.

### 6.3. Synthèse comparative

**Sécurité des données**  
En C, une structure publique laisse ses champs accessibles aux écritures directes.  
Un module opaque peut imposer le passage par des fonctions de validation.  
En C++, les membres privés rendent ce contrôle explicite dans la classe.  
La réforme reste définitive quelle que soit la catégorie de l’appareil.

**Lisibilité**  
En C, un découpage par module sépare les interfaces des implémentations.  
Un calcul central par catégorie peut néanmoins allonger les branchements.  
En C++, chaque formule se lit dans la classe du matériel concerné.  
Le calcul du total tient alors dans une boucle sur une interface commune.

**Gestion de la mémoire**  
En C, chaque allocation impose de prévoir sa libération, même en cas d’erreur.  
En C++, le propriétaire de chaque appareil est visible dans son type.  
Le retrait du vecteur détruit l’objet grâce au pointeur intelligent.  
Les pointeurs empruntés restent à surveiller après une suppression.

**Facilité d’évolution**  
Une union étiquetée en C impose de revoir les traitements qui dépendent du type.  
Une table de fonctions permet de limiter ces changements avec davantage de conventions.  
En C++, une nouvelle catégorie fournit les méthodes virtuelles attendues.  
Le menu et les tests évoluent tandis que les parcours du parc restent inchangés.
