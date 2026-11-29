#pragma once
// Port d'entree 8 bits (adresse 0x81) : l'interface (cases a cocher) fixe la valeur,
// le CPU la lit. Lecture seule pour le CPU.

class CPortEntree
{
private:
    unsigned char Valeur;

public:
    CPortEntree();
    ~CPortEntree();

public:
    void          RAZ();
    unsigned char Lire() const;                      // cote CPU
    void          FixeDepuisIHM(unsigned char Val);  // cote interface
};
