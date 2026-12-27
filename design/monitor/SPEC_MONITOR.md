# Scheda Monitor (800×480)

Proposta approvata da Valerio il 27/12/2026. Immagini in `mockup/`, richiesta in `../BRIEF_MONITOR.md`.
Colori, caratteri e componenti sono quelli già in uso (`ui_common.h`); coordinate dello schermo intero.

## 1. A cosa serve

Dire in un'occhiata se il Mac sta sforzando, chi è il responsabile e da quanto. I dati li misura l'app
**Monitor Mac** (`~/Documents/Claude/Monitor Mac`); il ponte `strumenti/ponte_computer.py` li manda alla scheda.

## 2. Dove sta

Terza scheda della pagina Computer: **Stato · Monitor · Comandi**.

| Scheda | x | larghezza |
|---|---|---|
| Stato | 152 | 104 |
| Monitor | 256 | 120 |
| Comandi | 376 | 128 |

Il nome del Mac a destra ha al massimo 256 px (pallino compreso), poi i puntini.

## 3. Con i dati

### 3.1 Giudizio (104,72 · 672×80)
- Cerchio 56 a 16,12: spunta `AQ_2` su `RAISED` se va bene; icona di avviso nera su `WARN` (attenzione) o
  `AQ_5` (grave).
- Titolo SB20 a 88,15 e riga M16 `TEXT_2` a 88,43, larghi 376: li scrive il Mac (`s` e `d`).
- Pulsante secondario "Apri sul Mac" a 480,12, 176×56. Mentre aspetta la risposta mostra lo spinner.

### 3.2 Chi sta lavorando (104,160 · 332×304)
5 righe ogni 50 px da y 50: nome M16, percentuale SB20 a destra, barra 300×6. La percentuale è di **tutto il
Mac** e la barra va da 0 a 100. Barra arancio solo se il Mac è sotto sforzo e il programma usa almeno il 40%.
Barra minima 2%, perché resti visibile.

### 3.3 Grafici (444,160 e 444,316 · 332×148)
Processore (scala 0–100) e Temperatura (30–110): valore SB30 in alto a destra, linea da 3 px con un punto al minuto
per 30 minuti, tre righe guida `RAISED`. Sotto: "30 min fa" e a destra "adesso" o "ventole N giri" (al centinaio).
Dove manca il dato la linea si interrompe. Arancio solo il grafico col problema: processore dall'80%, temperatura
da 100° o quando il Mac rallenta per il caldo. La linea si ridisegna una volta al minuto, i numeri a ogni pacchetto.

## 4. Senza dati

| Caso | Cosa si vede |
|---|---|
| Monitor Mac chiusa (nessun `PM1` da 30 s) | "Monitor Mac è chiusa" e pulsante verde "Apri sul Mac" |
| Scheda non abbinata | "Abbina la scheda al Mac" e pulsante "Abbina", che porta in Comandi |
| Nessun computer, non raggiungibile, in stop, programma vecchio | gli stessi blocchi della scheda Comandi |

## 5. Riquadro della Home

Con gli avvisi "Fa caldo" e "Processore al massimo" il dettaglio diventa il responsabile ("next-server 54%"), se
Monitor Mac lo sa, e il tocco apre la scheda Monitor. Negli altri casi tutto resta com'era.
"Resto del sistema" non è un programma e non viene mai indicato come responsabile.
Se Monitor Mac dice che il Mac rallenta per il caldo, si accende l'avviso di caldo.

## 6. Dati

Pacchetto UDP `PM1 {json}` sulla porta 3234, solo alla scheda abbinata, sotto i 768 byte. La scheda lo accetta solo
dall'indirizzo del Mac che manda lo stato (`PC1`).

| Chiave | Significato |
|---|---|
| `l` | 0 normale, 1 attenzione, 2 grave |
| `s`, `d` | titolo e riga del giudizio |
| `c`, `tc` | processore % e temperatura °C (-1 se manca) |
| `f` | giri delle ventole |
| `hot` | 1 se il Mac rallenta per il caldo |
| `top` | fino a 5 coppie [nome, % del Mac] |
| `hc`, `ht` | processore e temperatura, 30 valori al minuto, l'ultimo è adesso, -1 se manca |

Le altre chiavi (`g`, `m`, `mp`, `sw`, `tg`, `ts`, `tb`, `w`) oggi la scheda non le usa.

Il comando firmato `monitor` (porta 3235, come gli altri comandi) apre Monitor Mac sul Mac.
Dalla seriale: `COMPUTER` stampa anche l'ultimo `PM1`, `COMPUTER COMANDO monitor` apre l'app.
