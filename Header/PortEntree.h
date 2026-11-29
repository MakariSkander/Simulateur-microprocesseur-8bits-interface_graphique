#pragma once
// PortEntree.h : port d'entree 8 bits (adresse 0x81), pilote par 8 interrupteurs
#include "Peripherique.h"

class CPortEntree : public CPeripherique
{
public:
    CPortEntree();

    virtual bool    EstAdresse(uint8_t adresse) const;
    virtual uint8_t Lire(uint8_t adresse);
    virtual void    Ecrire(uint8_t adresse, uint8_t valeur);
    virtual uint8_t Observer(uint8_t adresse) const;
    virtual void    Reset();

    // Pour l'interface graphique : l'utilisateur agit sur les interrupteurs
    void    DefinirValeur(uint8_t valeur);                 // les 8 d'un coup
    void    DefinirInterrupteur(int numero, bool ferme);   // un seul (0 a 7)
    uint8_t Valeur() const;
    bool    Interrupteur(int numero) const;

private:
    uint8_t m_valeur;
};