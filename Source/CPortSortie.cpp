#include "pch.h"
#include "CPortSortie.h"

CPortSortie::CPortSortie()
{
    Valeur = 0;
}

CPortSortie::~CPortSortie()
{
}

void CPortSortie::RAZ()
{
    Valeur = 0;
}

unsigned char CPortSortie::Lire() const
{
    return Valeur;
}

void CPortSortie::Ecrire(unsigned char NouvelleValeur)
{
    Valeur = NouvelleValeur;
}
