#include "pch.h"
#include "CTimer8.h"
#include "Types.h"

CTimer8::CTimer8()
{
    RAZ();
}

CTimer8::~CTimer8()
{
}

void CTimer8::RAZ()
{
    Periode         = 0;
    Controle        = 0;
    Accumulateur    = 0;
    DemandeIT       = false;
    NbInterruptions = 0;
}

// Appele par le bus apres CHAQUE instruction avec le nombre de cycles consommes
void CTimer8::Tick(unsigned int Cycles)
{
    if (!EstActif())
        return;

    Accumulateur += Cycles;
    while (Accumulateur >= Periode)      // N cycles ecoules -> demande d'interruption
    {
        Accumulateur -= Periode;
        DemandeIT = true;
        NbInterruptions++;
    }
}

unsigned char CTimer8::LirePeriode() const  { return Periode; }
unsigned char CTimer8::LireControle() const { return Controle; }

void CTimer8::FixePeriode(unsigned char Val)
{
    Periode      = Val;
    Accumulateur = 0;                    // nouvelle periode : on recommence a compter
}

void CTimer8::FixeControle(unsigned char Val)
{
    Controle = Val;
}

bool CTimer8::InterruptionEnAttente() const
{
    return DemandeIT;
}

void CTimer8::Acquitter()
{
    DemandeIT = false;                   // le CPU a pris l'interruption : on baisse la ligne
}

// Actif si le bit 0 du controle vaut 1 ET la periode n'est pas nulle
bool CTimer8::EstActif() const
{
    return (Controle & MASQUE_TIMER_ACTIF) != 0 && Periode != 0;
}

unsigned int CTimer8::LireAccumulateur() const    { return Accumulateur; }
unsigned int CTimer8::LireNbInterruptions() const { return NbInterruptions; }
