; erreur_exemple.asm
; Programme volontairement faux, pour tester l'affichage des erreurs.

    LDI R9, 5           ; registre inexistant
    FOO R1, R2          ; instruction inconnue
    JMP nulle_part      ; etiquette inexistante
