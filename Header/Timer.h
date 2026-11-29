#pragma once
// Timer.h : timer (adresses 0x82 et 0x83)
//   0x82 : periode N en cycles
//   0x83 : controle, bit 0 = activer le timer
// Quand il est actif, tous les N cycles il s'incremente de 1 et leve une
// interruption, jusqu'a ce que le CPU l'acquitte.
#include "Peripherique.h"

class CTimer : public CPeripherique
{
public:
    CTimer();

    virtual bool    EstAdresse(uint8_t adresse) const;
    virtual uint8_t Lire(uint8_t adresse);
    virtual void    Ecrire(uint8_t adresse, uint8_t valeur);
    virtual uint8_t Observer(uint8_t adresse) const;
    virtual void    Tick(unsigned cycles);
    virtual bool    InterruptionEnAttente() const;
    virtual void    AcquitterInterruption();
    virtual void    Reset();

    // Pour l'interface graphique
    uint8_t  Periode() const;
    bool     EstActif() const;
    unsigned Compteur() const;     // nombre de fois que le timer s'est incremente

private:
    uint8_t  m_periode;
    bool     m_actif;
    unsigned m_accumulateur;       // cycles ecoules depuis la derniere echeance
    unsigned m_compteur;
    bool     m_it;                 // interruption demandee
};