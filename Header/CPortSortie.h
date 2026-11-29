#pragma once
// Port de sortie 8 bits (adresse 0x80) : le CPU ecrit, l'interface l'affiche sur les LEDs.

class CPortSortie
{
private:
    unsigned char Valeur;

public:
    CPortSortie();   // constructeur
    ~CPortSortie();  // destructeur

public:
    void          RAZ();
    unsigned char Lire() const;
    void          Ecrire(unsigned char NouvelleValeur);
};
