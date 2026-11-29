#include "PortEntree.h"

CPortEntree::CPortEntree()
{
    m_valeur = 0;
}

bool CPortEntree::EstAdresse(uint8_t adresse) const
{
    return adresse == ADRESSE_ENTREE;
}

uint8_t CPortEntree::Lire(uint8_t)
{
    return m_valeur;
}

// Le port d'entree est en lecture seule pour le programme : on ignore l'ecriture
void CPortEntree::Ecrire(uint8_t, uint8_t)
{
}

uint8_t CPortEntree::Observer(uint8_t) const
{
    return m_valeur;
}

// Les interrupteurs sont physiques : un Reset du processeur ne les deplace pas.
void CPortEntree::Reset()
{
}

void CPortEntree::DefinirValeur(uint8_t valeur)
{
    m_valeur = valeur;
}

void CPortEntree::DefinirInterrupteur(int numero, bool ferme)
{
    uint8_t masque = (uint8_t)(1 << (numero & 7));
    if (ferme)
        m_valeur = m_valeur | masque;
    else
        m_valeur = m_valeur & (uint8_t)(~masque);
}

uint8_t CPortEntree::Valeur() const
{
    return m_valeur;
}

bool CPortEntree::Interrupteur(int numero) const
{
    return ((m_valeur >> (numero & 7)) & 1) != 0;
}