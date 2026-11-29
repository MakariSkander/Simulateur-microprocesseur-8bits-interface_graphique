; copie_entrees.asm
; Recopie en boucle le port d'entree (0x81, cases a cocher)
; sur le port de sortie (0x80, LEDs).

boucle:
    LD  R0, 0x81        ; R0 <- interrupteurs
    ST  R0, 0x80        ; LEDs <- R0
    JMP boucle
