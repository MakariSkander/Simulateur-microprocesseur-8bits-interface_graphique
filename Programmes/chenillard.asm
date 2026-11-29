; chenillard.asm
; Une LED allumee qui se deplace de LED 0 vers LED 7, en boucle.

debut:
    LDI R0, 0x01        ; LED 0 allumee
boucle:
    ST  R0, 0x80        ; affichage sur les LEDs
    ADD R0, R0          ; decalage a gauche (x2)
    JNZ boucle          ; apres 0x80 + 0x80 = 0x00 (Z=1) : on recommence
    JMP debut
