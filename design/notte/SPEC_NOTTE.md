# Specifica · Schermo di notte

Proposta di Claude Design del 24 novembre 2026, chiesta da Valerio ("fai il 3": lo schermo di notte), senza brief. Si aggiunge a `home_giorni/SPEC_HOME_GIORNI.md`, `computer/SPEC_COMPUTER.md` e `fase6/SPEC_FASE6.md`: quello che qui non è nominato resta com'è. I nomi dei colori sono quelli della SPEC 6 §3.1, più i due nuovi del §3.

**In breve**
- Di sera, quando nessuno usa la scheda, oggi la Home resta al 15% per 10 minuti e poi lo schermo si spegne. Con lo **schermo di notte**, invece, la scheda mostra un **orologio tenue**: ora grande, data e una riga su domani (tempo, pioggia, alba).
  - È su fondo nero, in colori **caldi** (ambra), con la luce al **5%**.
  - Resta acceso tutta la notte, non illumina la stanza e si legge da lontano.
- **Quando:** dal tramonto all'alba nella città del meteo, dopo 2 minuti senza tocchi, con il **Mac non in uso** (spento, in stop o con il coperchio chiuso) e **senza musica** che suona. In tutti gli altri casi la scheda fa come oggi.
- **Il primo tocco** riaccende la Home a luce piena, senza premere niente (come oggi a schermo spento).
- In **Impostazioni** c'è una riga nuova, "Di notte", con due scelte: **Orologio tenue** (predefinita) o **Schermo spento** (il comportamento di oggi).
- Servono un'icona in più (check 28) e due colori nuovi. Nessun carattere nuovo: l'ora usa `CLOCK112`.

Mockup 800×480 in `notte/mockup/`, disegnati nel canvas alla pagina "Schermo di notte" (https://claude.ai/artifact/2BmkheovXWkQTH5Pqxk8tw):

| File | Cosa mostra |
|---|---|
| `01_notte.png` | orologio tenue con la riga di domani: pioggia al 40%, alba alle 7:18 |
| `02_notte-senza-meteo.png` | senza dati del meteo: solo ora e data |
| `03_notte-spostata.png` | dieci minuti dopo: tutto spostato di 12 px a destra e 8 in alto (§4.3) |
| `04_impostazioni.png` | Impostazioni con la riga "Di notte" |
| `05_di-notte.png` | pagina "Di notte" con le due scelte |

I mockup mostrano i colori a luce piena; sullo schermo vero, al 5%, sono molto più scuri.

---

## 1. Scelte

**Perché un orologio e non lo schermo spento.** Una scheda accesa accanto al computer, di notte, è utile come orologio da guardare da lontano. Le cose da tenere basse sono due:
- la **luce**: 5% invece del 15% della Home in luce bassa;
- la **luce blu**: niente bianco, solo ambra su nero. Il fondo nero `#000000` lascia passare solo il chiarore dell'illuminazione dietro lo schermo. A questo schermo non serve altro.

**Perché solo con il Mac non in uso.** Se Valerio lavora al Mac di sera, la Home deve restare a portata, come di giorno. L'orologio tenue serve quando la giornata alla scrivania è finita: il Mac dorme o ha il coperchio chiuso.

**Perché senza musica.** Con la musica che suona, Now playing resta in primo piano come oggi. Se la musica si ferma, dopo 2 minuti senza tocchi arriva l'orologio tenue.

**Cosa mostra.** Solo quello che serve guardando di notte:
- **ora**;
- **data**;
- **domani**: com'è il tempo, se piove e l'ora dell'alba.

Niente Spotify, niente riquadri, niente pulsanti: non si tocca niente, quindi non serve niente da toccare.

**Ambra e non rosso.** Il rosso puro si legge peggio e su uno schermo RGB565 a luce bassissima diventa granuloso. L'ambra scuro resta caldo, ma le cifre restano nitide.

---

## 2. Quando compare

Tutte queste condizioni insieme:

| Condizione | Come si sa |
|---|---|
| È notte | fra il tramonto e l'alba di oggi nella città del meteo (`WeatherDay.sunset` / `sunrise`, gli stessi dati di `night_brightness()` in `firmware.ino`). Senza dati del meteo o senza ora: **dalle 20:00 alle 7:00**. |
| Nessun tocco da 2 minuti | `DIM_AFTER_MS`, come oggi |
| Mac non in uso | non raggiungibile (SPEC_COMPUTER §7), oppure appena messo in stop, oppure coperchio chiuso (`lu` = −1 nel pacchetto `PC1`), oppure mai avviato |
| Niente musica | `/me/player` non in riproduzione, oppure Spotify non collegato o in pausa per il blocco |
| Scelta in Impostazioni | "Orologio tenue" (predefinita) |

- Se una condizione manca, vale il comportamento di oggi: dopo 2 minuti luce bassa al 15%, dopo 12 spento.
- Se cambia mentre l'orologio è acceso, l'orologio sparisce e si torna alla regola di oggi. Esempi: il Mac si apre, parte la musica dal telefono, arriva l'alba. Il conto dei minuti parte dall'ultimo tocco, quindi di solito lo schermo va subito al 15% o spento.
- Il ritorno alla Home dopo 2 minuti resta: l'orologio tenue si apre **al posto** della Home in luce bassa. Sotto, la Home è già pronta per il primo tocco.

---

## 3. Colori nuovi

| Nome | Hex | Uso |
|---|---|---|
| `NIGHT_1` | `#C08040` | ora |
| `NIGHT_2` | `#7A522A` | data, riga di domani, icone |

Il fondo è `RAIL #000000`. In RGB565 i due colori diventano `#C08040` → 0xC408 e `#7A522A` → 0x7A85: nessuna sfumatura.

---

## 4. Orologio tenue — `01`-`03`

Schermata intera, **senza barra laterale**. Fondo `#000000`. Tutto centrato su x 400; le y sono quelle della posizione di partenza (§4.3).

| Elemento | y | Stile |
|---|---|---|
| Ora | 128, alta 120 | `CLOCK112 NIGHT_1`, centrata. "23:47", senza zero davanti all'ora ("2:05"), come la Home. |
| Data | 260 | `M20 NIGHT_2`, centrata: "Lunedì 24 novembre" |
| Domani | 316, alta 28 | riga centrata `M20 NIGHT_2` (sotto) |

**Riga di domani**, in fila con 12 px fra gli elementi:
1. icona del tempo di domani 28 `NIGHT_2` (le stesse icone e regole della cella "Domani" della Home, sempre nella versione di giorno);
2. "Domani 9°/14°" (minima/massima);
3. solo se la pioggia di domani è almeno il 20%: goccia 20 + 4 px + "40%";
4. 12 px in più;
5. sole 28 + "alba 7:18" (alba di domani; dopo mezzanotte quella di oggi, perché "domani" diventa il giorno che inizia).

Dopo mezzanotte la riga dice ancora "Domani"? No: da mezzanotte all'alba la riga parla del **giorno appena iniziato**, che è quello che conta quando ci si sveglia. L'etichetta diventa **"Oggi"** ("Oggi 9°/14°", "alba 7:18").

Senza dati del meteo (`02`), o con il dato più vecchio di 6 ore: niente riga di domani. Ora e data restano dove sono.

### 4.1 Luce

- `BRIGHT_NIGHT_CLOCK` = **5%**, fissa: non segue il Mac (il Mac non è in uso).
- Se al 5% lo schermo sfarfalla o resta troppo chiaro, provare 3-8% (§7).

### 4.2 Ridisegni

- L'ora cambia una volta al minuto, con `ui_set_text()`.
- La riga di domani si aggiorna all'arrivo di dati nuovi del meteo.
- Niente secondi, niente animazioni.

### 4.3 Spostamento

L'immagine resta ferma per ore. Per non lasciare segni sullo schermo, **ogni 10 minuti** tutto il gruppo (ora, data, riga) si sposta di qualche pixel, girando in ordine fra 9 posizioni:
- x: −12, 0, +12;
- y: −8, 0, +8.

`03` mostra la posizione (+12, −8). Lo spostamento coincide con il cambio del minuto, così si ridisegna una volta sola.

### 4.4 Tocco

- Il **primo tocco** riaccende la luce piena e mostra la Home, ma **non preme niente**: è lo stesso meccanismo dello schermo spento, `lvgl_port_swallow_touch()`.
- Da lì valgono le regole di sempre.

---

## 5. Impostazioni — `04`

Riga nuova **"Di notte"** fra Città del meteo e Informazioni: Wi-Fi a 64, Computer a 144, Città del meteo a 224, **Di notte a 304**, Informazioni a **384**. Sono 5 righe: entrano senza pagine (SPEC_HOME_GIORNI §6).

| Elemento | Contenuto |
|---|---|
| Icona | moon 28 `TEXT_2` nel cerchio 56 `SURFACE` |
| Titolo | "Di notte" |
| Sotto | "Orologio tenue dal tramonto all'alba" oppure "Schermo spento, come di giorno" |
| Tocco | tutta la riga (premuta: `PRESSED`) → pagina "Di notte" |

## 6. Pagina "Di notte" — `05`

Barra laterale con la voce Home accesa; freccia indietro a `88,0`; titolo "Di notte" `SB24` a `156,17`.

Due righe 712×80 a `88,64` e `88,144`, senza cerchio dell'icona. Coordinate relative alla riga:

| Elemento | x,y | Stile |
|---|---|---|
| Titolo | 24,15 | `SB20 TEXT` |
| Sotto | 24,43, L 600 | `M16 TEXT_2`, 1 riga |
| Scelta attiva | 652,26 | check 28 `ACCENT` |

| Riga | Titolo | Sotto |
|---|---|---|
| 1 | "Orologio tenue" | "Ora, data e domani in colori caldi, con pochissima luce" |
| 2 | "Schermo spento" | "Come di giorno: luce bassa dopo 2 minuti, spento dopo 12" |

Spiegazione, `M16 TEXT_3`, a `112,248` L 640, su 3 righe: "Di notte vuol dire dal tramonto all'alba nella città del meteo. Con il Mac acceso e aperto, o con la musica che suona, la scheda fa come di giorno. Il primo tocco riaccende la luce senza premere niente."

- Il tocco su una riga la sceglie subito e sposta il segno. Si resta nella pagina; premuta: fondo `PRESSED`.
- La scelta si salva in NVS e resta dopo un riavvio. Predefinita: Orologio tenue.

---

## 7. Icone, caratteri, colori

| Cosa | Aggiungere |
|---|---|
| `font_ic_28` | check `0xF00C` (oggi è solo in `font_ic_20` e, con i comandi del Mac, in `font_ic_40`) |
| Colori | `NIGHT_1`, `NIGHT_2` (§3) |

Già presenti: moon 28, sole 28 e icone del meteo 28 (`font_ic_28`), goccia 20, `CLOCK112`, `M20`.

---

## 8. Modifiche alle SPEC precedenti

- **SPEC_HOME_GIORNI §6 (Impostazioni):** riga "Di notte" a 304; Informazioni scende a 384.
- **Luce dello schermo** (`update_backlight()` in `firmware.ino`, regola descritta nel CLAUDE.md, non in una SPEC): con le condizioni del §2, dopo 2 minuti l'orologio tenue al 5% prende il posto della Home al 15%, e lo schermo non si spegne più dopo 12 minuti.
- **SPEC 6 §3.1:** due colori in più.

---

## 9. Da verificare sul dispositivo (Claude Code)

1. **Luce al 5%:** che non sfarfalli (il PWM molto basso a volte sfarfalla) e che l'ora si legga a 2 metri al buio. Provare 3, 5 e 8%; Valerio sceglie.
2. **Colore:** che l'ambra al 5% resti ambra e non diventi marrone spento. Se succede, `NIGHT_1` `#D08A45` e `NIGHT_2` `#8A5E30`.
3. **Fondo nero:** se lo schermo spento è molto più buio dell'orologio tenue, la differenza è il chiarore dell'illuminazione dietro lo schermo; va bene così.
4. **Condizioni:** coperchio del Mac chiuso → l'orologio arriva dopo 2 minuti; coperchio aperto → la regola di oggi. Musica dal telefono → niente orologio; la musica si ferma → orologio dopo 2 minuti.
5. **Primo tocco:** toccando dove sotto c'è il play della Home, la musica **non** deve partire.
6. **Alba:** all'ora dell'alba l'orologio sparisce da solo, e lo schermo va al 15% o spento secondo i minuti passati dall'ultimo tocco.
7. **Spostamento:** che ogni 10 minuti il gruppo si sposti senza lampi.
8. **Prova veloce:** un comando seriale tipo `NOTTE ORA` (orologio subito, senza aspettare) e `NOTTE FINE`, come `INATTIVO s`.
