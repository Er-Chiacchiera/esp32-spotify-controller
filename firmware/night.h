// Schermo di notte (design/notte/SPEC_NOTTE.md): dal tramonto all'alba, dopo 2 minuti senza tocchi, con il
// Mac non in uso e senza musica, al posto della Home al 15% c'è un orologio tenue al 5% che resta acceso.
#pragma once

#include <stdint.h>
#include <time.h>

void night_init();  // legge la scelta salvata (NVS, namespace "notte")

// Scelta in Impostazioni › Di notte: true "Orologio tenue" (predefinita), false "Schermo spento"
bool night_clock_enabled();
void night_set_clock_enabled(bool on);

// Dal loop di firmware.ino, a ogni giro: idle_ms = tempo dall'ultimo tocco. Rilegge le condizioni
// (ogni secondo, il sole ogni minuto) e dice se l'orologio tenue va acceso.
bool night_update(uint32_t idle_ms);
// Per l'interfaccia (altro task): l'ultimo valore di night_update()
bool night_clock_on();

// Notte dal tramonto all'alba di oggi nella città del meteo; senza dati dalle 20:00 alle 7:00. False senza ora.
bool night_is_night(time_t now);

// Comando seriale "NOTTE": stampa le condizioni. "NOTTE ORA" accende l'orologio subito (fino al primo
// tocco o a "NOTTE FINE"), senza guardare le condizioni.
void night_serial(const char *args);
