#include "pch.h"
#include "CPortEntree.h"

CPortEntree::CPortEntree()
{
    Valeur = 0;
}

CPortEntree::~CPortEntree()
{
}

void CPortEntree::RAZ()
{
    Valeur = 0;
}

unsigned char CPortEntree::Lire() const
{
    return Valeur;
}

void CPortEntree::FixeDepuisIHM(unsigned char Val)
{
    Valeur = Val;
}
