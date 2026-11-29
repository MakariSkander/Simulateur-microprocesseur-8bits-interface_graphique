#include "Bus.h"

CBus::CBus()
{
    m_periph.push_back(&m_sortie);
    m_periph.push_back(&m_entree);
    m_periph.push_back(&m_timer);
    Reset();
}

// Cherche le peripherique qui repond a cette adresse (0 si c'est de la memoire)
CPeripherique* CBus::Trouver(uint8_t adresse) const
{
    for (int i = 0; i < (int)m_periph.size(); i++)
    {
        if (m_periph[i]->EstAdresse(adresse))
            return m_periph[i];
    }
    return 0;
}

uint8_t CBus::Lire(uint8_t adresse)
{
    CPeripherique* p = Trouver(adresse);
    if (p != 0)
        return p->Lire(adresse);
    return m_ram[adresse];
}

void CBus::Ecrire(uint8_t adresse, uint8_t valeur)
{
    CPeripherique* p = Trouver(adresse);
    if (p != 0)
        p->Ecrire(adresse, valeur);
    else
        m_ram[adresse] = valeur;
}

uint8_t CBus::Observer(uint8_t adresse) const
{
    CPeripherique* p = Trouver(adresse);
    if (p != 0)
        return p->Observer(adresse);
    return m_ram[adresse];
}

// Le CPU dit combien de cycles viennent de passer : on previent les peripheriques
void CBus::Tick(unsigned cycles)
{
    for (int i = 0; i < (int)m_periph.size(); i++)
        m_periph[i]->Tick(cycles);
}

bool CBus::InterruptionEnAttente() const
{
    for (int i = 0; i < (int)m_periph.size(); i++)
    {
        if (m_periph[i]->InterruptionEnAttente())
            return true;
    }
    return false;
}

void CBus::AcquitterInterruption()
{
    for (int i = 0; i < (int)m_periph.size(); i++)
    {
        if (m_periph[i]->InterruptionEnAttente())
            m_periph[i]->AcquitterInterruption();
    }
}

void CBus::Reset()
{
    for (int i = 0; i < 256; i++)
        m_ram[i] = 0;

    for (int i = 0; i < (int)m_periph.size(); i++)
        m_periph[i]->Reset();
}

bool CBus::Charger(const std::vector<uint8_t>& code)
{
    if ((int)code.size() > TAILLE_PROGRAMME)
        return false;

    Reset();
    for (int i = 0; i < (int)code.size(); i++)
        m_ram[i] = code[i];
    return true;
}

CPortSortie& CBus::Sortie() { return m_sortie; }
CPortEntree& CBus::Entree() { return m_entree; }
CTimer& CBus::Timer() { return m_timer; }