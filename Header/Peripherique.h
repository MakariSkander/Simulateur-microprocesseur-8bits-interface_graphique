#pragma once
// Peripherique.h : classe abstraite de tous les peripheriques + adresses
#include <cstdint>

const uint8_t ADRESSE_SORTIE = 0x80;   // port de sortie (8 LED)
const uint8_t ADRESSE_ENTREE = 0x81;   // port d'entree (8 interrupteurs)
const uint8_t ADRESSE_TIMER_N = 0x82;   // timer : periode N (en cycles)
const uint8_t ADRESSE_TIMER_CTRL = 0x83;   // timer : controle (bit 0 = activer)

class CPeripherique
{
public:
    virtual ~CPeripherique() {}

    virtual bool    EstAdresse(uint8_t adresse) const = 0;
    virtual uint8_t Lire(uint8_t adresse) = 0;
    virtual void    Ecrire(uint8_t adresse, uint8_t valeur) = 0;
    virtual uint8_t Observer(uint8_t adresse) const = 0;   // sans effet de bord

    virtual void    Tick(unsigned) {}
    virtual bool    InterruptionEnAttente() const { return false; }
    virtual void    AcquitterInterruption() {}

    virtual void    Reset() = 0;
};
