#include "Timer.h"

CTimer::CTimer()
{
    Reset();
}

bool CTimer::EstAdresse(uint8_t adresse) const
{
    return adresse == ADRESSE_TIMER_N || adresse == ADRESSE_TIMER_CTRL;
}

uint8_t CTimer::Lire(uint8_t adresse)
{
    return Observer(adresse);      // le timer n'a pas d'effet de bord en lecture
}

void CTimer::Ecrire(uint8_t adresse, uint8_t valeur)
{
    if (adresse == ADRESSE_TIMER_N)
    {
        m_periode = valeur;
        m_accumulateur = 0;
    }
    else if (adresse == ADRESSE_TIMER_CTRL)
    {
        m_actif = (valeur & 1) != 0;
        m_accumulateur = 0;
    }
}

uint8_t CTimer::Observer(uint8_t adresse) const
{
    if (adresse == ADRESSE_TIMER_N)
        return m_periode;
    if (adresse == ADRESSE_TIMER_CTRL)
        return m_actif ? 1 : 0;
    return 0;
}

// Appele par le CPU apres chaque instruction
void CTimer::Tick(unsigned cycles)
{
    if (!m_actif || m_periode == 0)
        return;

    m_accumulateur = m_accumulateur + cycles;

    while (m_accumulateur >= m_periode)
    {
        m_accumulateur = m_accumulateur - m_periode;
        m_compteur++;
        m_it = true;               // on demande une interruption
    }
}

bool CTimer::InterruptionEnAttente() const
{
    return m_it;
}

void CTimer::AcquitterInterruption()
{
    m_it = false;
}

void CTimer::Reset()
{
    m_periode = 0;
    m_actif = false;
    m_accumulateur = 0;
    m_compteur = 0;
    m_it = false;
}

uint8_t CTimer::Periode() const
{
    return m_periode;
}

bool CTimer::EstActif() const
{
    return m_actif;
}

unsigned CTimer::Compteur() const
{
    return m_compteur;
}