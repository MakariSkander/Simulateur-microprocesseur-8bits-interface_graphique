#pragma once
// Bus.h : CBus, le vrai bus . Il herite de IBus .
//   0x00-0x7F memoire (programme)   0x80 sortie   0x81 entree
//   0x82-0x83 timer                 0x84-0xFF memoire (pile)
#include <vector>
#include <cstdint>
#include "IBus.h"
#include "Peripherique.h"
#include "PortSortie.h"
#include "PortEntree.h"
#include "Timer.h"

class CBus : public IBus
{
public:
    static const int TAILLE_PROGRAMME = 0x80;    // le programme tient dans 0x00-0x7F

    CBus();

    // ---- Les 6 fonctions de IBus ----
    virtual uint8_t Lire(uint8_t adresse);
    virtual void    Ecrire(uint8_t adresse, uint8_t valeur);
    virtual uint8_t Observer(uint8_t adresse) const;
    virtual void    Tick(unsigned cycles);
    virtual bool    InterruptionEnAttente() const;
    virtual void    AcquitterInterruption();

    // ---- Fonctions de la partie B ----
    // Remet la memoire et les peripheriques a zero, puis copie le code machine
    // a partir de l'adresse 0. Retourne false si le code depasse 128 octets.
    bool Charger(const std::vector<uint8_t>& code);

    // Remet toute la memoire et les peripheriques a zero
    void Reset();

    // ---- Acces pour l'interface graphique ----
    CPortSortie& Sortie();
    CPortEntree& Entree();
    CTimer& Timer();

private:
    uint8_t m_ram[256];
    CPortSortie m_sortie;
    CPortEntree m_entree;
    CTimer      m_timer;
    std::vector<CPeripherique*> m_periph;   // liste des 3 peripheriques

    CPeripherique* Trouver(uint8_t adresse) const;   // peripherique de cette adresse, ou 0
};