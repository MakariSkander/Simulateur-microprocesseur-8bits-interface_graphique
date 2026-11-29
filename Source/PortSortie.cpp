#include "PortSortie.h"

CPortSortie::CPortSortie()
{
    m_valeur = 0;
}

bool CPortSortie::EstAdresse(uint8_t adresse) const
{
    return adresse == ADRESSE_SORTIE;
}

uint8_t CPortSortie::Lire(uint8_t)
{
    return m_valeur;               // on peut relire ce qu'on a ecrit
}

void CPortSortie::Ecrire(uint8_t, uint8_t valeur)
{
    m_valeur = valeur;
}

uint8_t CPortSortie::Observer(uint8_t) const
{
    return m_valeur;
}

void CPortSortie::Reset()
{
    m_valeur = 0;
}

uint8_t CPortSortie::Valeur() const
{
    return m_valeur;
}

bool CPortSortie::Led(int numero) const
{
    return ((m_valeur >> (numero & 7)) & 1) != 0;
}