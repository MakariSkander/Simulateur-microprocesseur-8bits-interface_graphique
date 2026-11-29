#include "pch.h"
#include "CBus.h"
#include "Types.h"

CBus::CBus()
{
    RAZ();
}

CBus::~CBus()
{
}

void CBus::RAZ()
{
    for (unsigned int i = 0; i < TAILLE_MEMOIRE; i++)
        Memoire[i] = 0;
    Sortie.RAZ();
    Entree.RAZ();
    Timer8.RAZ();
}

// Copie le code machine a partir de l'adresse 0x00 (zone code : 0x00-0x7F)
bool CBus::ChargerProgramme(const std::vector<uint8_t>& Code)
{
    if (Code.size() > TAILLE_CODE_MAX)
        return false;                                    // ecraserait les peripheriques
    for (unsigned int i = 0; i < Code.size(); i++)
        Memoire[ADR_CODE_DEBUT + i] = Code[i];
    return true;
}

// ---------------- Contrat IBus ----------------

uint8_t CBus::Observer(uint8_t Adresse) const
{
    switch (Adresse)
    {
    case ADR_PORT_SORTIE:   return Sortie.Lire();
    case ADR_PORT_ENTREE:   return Entree.Lire();
    case ADR_TIMER_PERIODE: return Timer8.LirePeriode();
    case ADR_TIMER_CTRL:    return Timer8.LireControle();
    default:                return Memoire[Adresse];     // code, donnees, RAM, pile
    }
}

uint8_t CBus::Lire(uint8_t Adresse)
{
    return Observer(Adresse);                            // aucune lecture n'a d'effet de bord ici
}

void CBus::Ecrire(uint8_t Adresse, uint8_t Valeur)
{
    switch (Adresse)
    {
    case ADR_PORT_SORTIE:   Sortie.Ecrire(Valeur);       break;
    case ADR_PORT_ENTREE:   /* lecture seule */          break;
    case ADR_TIMER_PERIODE: Timer8.FixePeriode(Valeur);  break;
    case ADR_TIMER_CTRL:    Timer8.FixeControle(Valeur); break;
    default:                Memoire[Adresse] = Valeur;   break;
    }
}

void CBus::Tick(unsigned Cycles)
{
    Timer8.Tick(Cycles);                                 // le timer avance du meme nombre de cycles
}

bool CBus::InterruptionEnAttente() const
{
    return Timer8.InterruptionEnAttente();
}

void CBus::AcquitterInterruption()
{
    Timer8.Acquitter();
}
