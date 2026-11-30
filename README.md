# Simulateur de microcontrôleur 8 bits (MFC, C++)

Projet M1 EEA / TSI. Ouvrir **`simulation_App.sln`** dans **Visual Studio 2022** (pas VS Code),
puis *Générer → Régénérer la solution* et **F5**.

## Organisation du projet

| Dossier | Contenu |
|---|---|
| `Header/` | Tous les `.h` |
| `Source/` | Tous les `.cpp` |
| `Programmes/` | Programmes assembleur de test (`.asm`) |
| `res/` | Icône et ressources |
| `simulationApp.rc` | Disposition de la fenêtre |

## Qui a fait quoi

| Partie | Fichiers | Rôle |
|---|---|---|
| Processeur | `Processeur.h/.cpp`, `IBus.h` | CPU 8 bits : R0–R7, PC, SP, indicateurs Z/C/N, 17 instructions, interruptions |
| Assembleur (Kevin)| `CAssembleur.h/.cpp` | Fichier `.asm` → code machine (3 octets par instruction) |
| Bus, mémoire et périphériques (Wassim) | `Bus.h/.cpp`, `Peripherique.h`, `PortSortie.h/.cpp`, `PortEntree.h/.cpp`, `Timer.h/.cpp` | `CBus` implémente `IBus` : RAM 256 octets, LEDs (0x80), interrupteurs (0x81), timer (0x82–0x83) |
| Interface graphique (Skandar et Ahmed) | `simulation_AppDlg.h/.cpp`, `CLedIndicator.h/.cpp`, `CChargeur.h/.cpp`, `Types.h`, `simulationApp.rc` | Fenêtre, thread d'exécution, chargement des programmes, affichage |

Les fichiers des autres parties sont repris **sans modification** depuis le dépôt
[Assembleur_Projet_M1EEA](https://github.com/castor-junior/Assembleur_Projet_M1EEA).
Ils sont compilés sans en-tête précompilé (réglage du projet), donc pas besoin d'y ajouter `#include "pch.h"`.
Pour les mettre à jour : remplacer le fichier dans `Header/` ou `Source/` et recompiler.

**Mémoire :** la RAM de 256 octets est simulée dans `CBus` (`m_ram`). Si une simulation de la mémoire
plus complète est ajoutée plus tard, elle se branchera dans `CBus` sans toucher à l'interface.

## Carte mémoire (contrat `IBus.h`, adresses dans `Peripherique.h`)

| Adresse | Rôle |
|---|---|
| `0x00–0x7F` | Code et données du programme (128 octets max) |
| `0x80` | Port de sortie (8 LEDs) |
| `0x81` | Port d'entrée (8 interrupteurs), lecture seule |
| `0x82` | Timer : période N en cycles |
| `0x83` | Timer : contrôle (bit 0 = activer) |
| `0x84–0xFF` | RAM, la pile descend depuis `0xFF` |

Le timer demande une interruption toutes les N cycles ; le vecteur d'interruption est à `0x03`
(un programme qui utilise les interruptions commence par `JMP main`).

## Utilisation

1. **Charger programme** : choisir un `.asm` → il est assemblé et chargé à l'adresse `0x00`.
   En cas d'erreur, la liste des erreurs (avec numéro de ligne) s'affiche.
2. **Pas à pas** : exécute une instruction.
3. **Run / Pause** : exécution continue (1 instruction / 100 ms) dans un thread séparé.
4. **Points d'arrêt** : adresse en hexa, multiple de 3 (une instruction = 3 octets).
5. **RAZ** : remet CPU, mémoire et périphériques à zéro et recharge le programme.

L'affichage montre les LEDs, PC, timer, ports, registres R0–R7, SP, indicateurs, cycles
et l'instruction courante avec sa ligne dans le fichier source.

## Programmes de test (`Programmes/`)

| Fichier | Ce qu'on doit voir |
|---|---|
| `copie_entrees.asm` | Les LEDs recopient les cases cochées |
| `chenillard.asm` | Une LED qui se déplace de 0 à 7 en boucle |
| `timer_interruption.asm` | Les LEDs comptent en binaire grâce aux interruptions du timer |
| `test.asm` | Programme de l'assembleur, se termine par HALT, réserver au test de l'assembleur seul |
| `erreur_exemple.asm` | Programme faux : affiche les erreurs d'assemblage |
