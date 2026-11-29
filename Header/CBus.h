#pragma once
// ============================================================
//  CBus : memoire + peripheriques (partie B)
//  Implemente le contrat IBus de l'equipe : le processeur (CProcesseur)
//  ne connait QUE IBus, et passe par ici pour chaque lecture / ecriture.
//
//  Carte memoire (voir Types.h) :
//    0x00-0x7F code | 0x80 sortie | 0x81 entree | 0x82 periode timer
//    0x83 controle timer | 0x84-0xFF RAM + pile
// ============================================================
#include <cstdint>
#include <vector>
#include "IBus.h"
#include "CPortSortie.h"
#include "CPortEntree.h"
#include "CTimer8.h"

class CBus : public IBus
{
private:
    uint8_t     Memoire[256];   // RAM complete (les adresses 0x80-0x83 vont aux peripheriques)
    CPortSortie Sortie;
    CPortEntree Entree;
    CTimer8     Timer8;

public:
    CBus();
    ~CBus();

public:
    // ---- Contrat IBus (appele par le CPU) ----
    uint8_t Lire(uint8_t Adresse) override;
    void    Ecrire(uint8_t Adresse, uint8_t Valeur) override;
    uint8_t Observer(uint8_t Adresse) const override;   // sans effet de bord (affichage)
    void    Tick(unsigned Cycles) override;
    bool    InterruptionEnAttente() const override;
    void    AcquitterInterruption() override;

    // ---- Gestion (appele par l'interface) ----
    void RAZ();                                          // efface memoire + peripheriques
    bool ChargerProgramme(const std::vector<uint8_t>& Code);  // false si > 128 octets

    CPortSortie&       PortSortie()       { return Sortie; }
    const CPortSortie& PortSortie() const { return Sortie; }
    CPortEntree&       PortEntree()       { return Entree; }
    const CPortEntree& PortEntree() const { return Entree; }
    CTimer8&           Timer()            { return Timer8; }
    const CTimer8&     Timer() const      { return Timer8; }
};
