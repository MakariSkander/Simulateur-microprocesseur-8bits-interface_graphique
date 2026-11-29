#pragma once
// ============================================================
//  Types.h - constantes du programme utilisees par l'interface
//  (les adresses des peripheriques sont dans Peripherique.h, partie B)
//    0x00-0x7F : code et donnees du programme
//    0x80-0x83 : peripheriques (sortie, entree, timer)
//    0x84-0xFF : RAM, la pile descend depuis 0xFF
// ============================================================

const unsigned char ADR_CODE_FIN    = 0x7F;   // derniere adresse de la zone programme
const unsigned int  TAILLE_CODE_MAX = 0x80;   // 128 octets = 42 instructions
const unsigned char TAILLE_INSTR    = 3;      // [opcode][op1][op2]
