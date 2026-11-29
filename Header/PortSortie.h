#pragma once
// PortSortie.h : port de sortie 8 bits (adresse 0x80), represente par 8 LED
#include "Peripherique.h"

class CPortSortie : public CPeripherique
{
public:
    CPortSortie();

    virtual bool    EstAdresse(uint8_t adresse) const;
    virtual uint8_t Lire(uint8_t adresse);
    virtual void    Ecrire(uint8_t adresse, uint8_t valeur);
    virtual uint8_t Observer(uint8_t adresse) const;
    virtual void    Reset();

    // Pour l'interface graphique
    uint8_t Valeur() const;        // les 8 LED d'un coup
    bool    Led(int numero) const; // LED 0 a 7 (true = allumee)

private:
    uint8_t m_valeur;
};