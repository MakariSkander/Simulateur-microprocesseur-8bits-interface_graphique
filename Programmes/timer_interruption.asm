; timer_interruption.asm
; Le timer demande une interruption tous les 20 cycles.
; La routine d'interruption compte dans R7 et affiche le compteur sur les LEDs.
; Le vecteur d'interruption est a l'adresse 0x03 : le programme commence donc
; par sauter par-dessus.

    JMP main            ; 0x00
    JMP isr             ; 0x03 : vecteur d'interruption

main:
    LDI R7, 0x00        ; compteur d'interruptions
    LDI R2, 0x01        ; constante 1
    LDI R1, 20          ; periode du timer = 20 cycles
    ST  R1, 0x82
    LDI R1, 0x01        ; activer le timer (bit 0)
    ST  R1, 0x83
attente:
    JMP attente         ; boucle infinie, le travail se fait dans l'interruption

isr:
    ADD R7, R2          ; compteur + 1
    ST  R7, 0x80        ; LEDs <- compteur
    RETI
