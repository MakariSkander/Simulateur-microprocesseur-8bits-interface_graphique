#include "pch.h"
#include "CChargeur.h"
#include "CAssembleur.h"
#include "Processeur.h"
#include <sstream>
#include <cstdio>

CChargeur::CChargeur()
{
}

CChargeur::~CChargeur()
{
}

SResultatAssemblage CChargeur::Assembler(const std::string& Chemin)
{
    SResultatAssemblage resultat;
    CAssembleur assembleur;

    resultat.Ok = assembleur.assemble(Chemin);

    if (resultat.Ok)
    {
        resultat.Code = assembleur.getCodeMachine();
        for (const SInfoInstruction& info : assembleur.getInfo())
            resultat.LigneSource[info.adresse] = info.nrLigne;
    }
    else
    {
        // CAssembleur n'affiche ses erreurs que sur std::cout (afficheErreurs).
        // On redirige cout vers une chaine le temps de l'appel, sans modifier son code.
        std::ostringstream tampon;
        std::streambuf* ancien = std::cout.rdbuf(tampon.rdbuf());
        assembleur.afficheErreurs();
        std::cout.rdbuf(ancien);
        resultat.Erreurs = tampon.str();
        if (resultat.Erreurs.empty())
            resultat.Erreurs = "Erreur d'assemblage inconnue";
    }
    return resultat;
}

// Meme syntaxe que l'assembleur, pour afficher l'instruction courante
std::string CChargeur::Desassembler(uint8_t Opcode, uint8_t Op1, uint8_t Op2)
{
    char texte[48];
    const char* nom = CProcesseur::NomInstruction(Opcode);

    switch (Opcode)
    {
    case OP_LDI:
        snprintf(texte, sizeof(texte), "%s R%u, 0x%02X", nom, (unsigned)Op1, (unsigned)Op2);
        break;
    case OP_LD:
    case OP_ST:
        snprintf(texte, sizeof(texte), "%s R%u, 0x%02X", nom, (unsigned)Op1, (unsigned)Op2);
        break;
    case OP_MOV: case OP_ADD: case OP_SUB:
    case OP_AND: case OP_OR:  case OP_CMP:
        snprintf(texte, sizeof(texte), "%s R%u, R%u", nom, (unsigned)Op1, (unsigned)Op2);
        break;
    case OP_JMP: case OP_JZ: case OP_JNZ: case OP_CALL:
        snprintf(texte, sizeof(texte), "%s 0x%02X", nom, (unsigned)Op1);
        break;
    default:                                    // NOP, RET, RETI, HALT, inconnu
        snprintf(texte, sizeof(texte), "%s", nom);
        break;
    }
    return texte;
}
