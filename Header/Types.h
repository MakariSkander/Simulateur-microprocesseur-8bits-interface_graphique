#pragma once
// ============================================================
//  Types.h - carte memoire du microcontroleur 8 bits
//  IDENTIQUE au contrat de l'equipe (IBus.h) :
//    0x00-0x7F : code et donnees du programme
//    0x80      : port de sortie (8 LEDs)
//    0x81      : port d'entree (8 interrupteurs) - lecture seule
//    0x82      : timer, periode N (en cycles)
//    0x83      : timer, controle (bit 0 = activer)
//    0x84-0xFF : RAM, la pile descend depuis 0xFF
//  Cours C/C++ : unsigned char = 8 bits non signe (0..255)
// ============================================================

const unsigned char ADR_CODE_DEBUT    = 0x00;
const unsigned char ADR_CODE_FIN      = 0x7F;
const unsigned int  TAILLE_CODE_MAX   = 0x80;   // 128 octets = 42 instructions

const unsigned char ADR_PORT_SORTIE   = 0x80;
const unsigned char ADR_PORT_ENTREE   = 0x81;
const unsigned char ADR_TIMER_PERIODE = 0x82;
const unsigned char ADR_TIMER_CTRL    = 0x83;
const unsigned char ADR_RAM_DEBUT     = 0x84;

const unsigned int  TAILLE_MEMOIRE    = 256;
const unsigned char TAILLE_INSTR      = 3;      // [opcode][op1][op2]

// Masque du registre de controle du timer (operateurs binaires & |)
const unsigned char MASQUE_TIMER_ACTIF = 0x01;  // bit 0 : 0000 0001
