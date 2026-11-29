#pragma once
// ============================================================
//  CChargeur : lien entre l'assembleur de l'equipe (CAssembleur) et l'interface
//   - Assembler() : fichier .asm -> code machine + erreurs en texte + lignes source
//   - Desassembler() : 3 octets -> texte lisible ("ADD R0, R1") pour l'affichage
//  C++ standard uniquement (pas de MFC).
// ============================================================
#include <cstdint>
#include <string>
#include <vector>
#include <map>

struct SResultatAssemblage
{
    bool                 Ok = false;
    std::vector<uint8_t> Code;             // octets a charger a partir de 0x00
    std::string          Erreurs;          // messages d'erreur (une ligne par erreur)
    std::map<int, int>   LigneSource;      // adresse -> numero de ligne dans le .asm
};

class CChargeur
{
public:
    CChargeur();
    ~CChargeur();

public:
    static SResultatAssemblage Assembler(const std::string& Chemin);
    static std::string         Desassembler(uint8_t Opcode, uint8_t Op1, uint8_t Op2);
};
