#pragma once
// ============================================================
//  CTimer8 : timer du microcontroleur (contrat IBus.h)
//   - 0x82 : Periode N (en cycles CPU), 0 = timer inactif
//   - 0x83 : Controle, bit 0 = activer
//   - a chaque instruction, le CPU appelle Tick(cycles) via le bus
//   - toutes les N cycles : une interruption est demandee
//   - le CPU appelle Acquitter() quand il prend l'interruption
// ============================================================

class CTimer8
{
private:
    unsigned char Periode;          // N, registre 0x82
    unsigned char Controle;         // registre 0x83
    unsigned int  Accumulateur;     // cycles comptes depuis la derniere interruption
    bool          DemandeIT;        // ligne d'interruption
    unsigned int  NbInterruptions;  // nombre d'interruptions generees (affichage)

public:
    CTimer8();
    ~CTimer8();

public:
    void RAZ();
    void Tick(unsigned int Cycles);

    // registres (acces CPU)
    unsigned char LirePeriode() const;
    unsigned char LireControle() const;
    void          FixePeriode(unsigned char Val);
    void          FixeControle(unsigned char Val);

    // interruption
    bool InterruptionEnAttente() const;
    void Acquitter();

    // pratique pour l'affichage
    bool         EstActif() const;
    unsigned int LireAccumulateur() const;
    unsigned int LireNbInterruptions() const;
};
