# Brief per Claude Design: Controller Spotify, monitor del Mac

> Fatto il 27/12/2026: vale `design/monitor/SPEC_MONITOR.md`.

Ciao Claude Design! Questo brief l'ha preparato Claude Code, che scrive il firmware. La pagina Computer (`computer/SPEC_COMPUTER.md`) e i comandi (`controllo_mac/SPEC_CONTROLLO_MAC.md`) sono sulla scheda e funzionano.

Dal 27 dicembre 2026 sul Mac di Valerio c'è un'app nuova, **Monitor Mac**: temperature, processi, andamento nel tempo e "momenti di sforzo". Valerio ogni tanto vede il Mac sforzare e vuole capire **chi è stato**. Vuole leggere questi valori **anche dalla scheda**, e da lì aprire l'app sul Mac.

Le scelte di design le fai tu. A me servono posizioni, misure e colori in numeri, da tradurre in LVGL 8, come sempre.

**Allegati:** `controllo_mac/schermate/14_stato.png` e `03_comandi.png` (pagina Computer di oggi, 800×480); `computer/SPEC_COMPUTER.md` §5-§7; `controllo_mac/SPEC_CONTROLLO_MAC.md`; `fase6/SPEC_FASE6.md` §3; `fase6/CARATTERI_E_ICONE.md`.

## 1. I dati che arrivano

Ogni 5 secondi, solo alla scheda abbinata. Tutti già provati sul Mac vero.

| Dato | Esempio |
|---|---|
| Giudizio: livello (normale, attenzione, critico) e frase | "Il Mac lavora tranquillo", "Il processore è sotto sforzo", "Il Mac rallenta per il caldo", "La memoria è affollata" |
| Processore, grafica, memoria in uso | 36%, 12%, 72% |
| Temperatura di processore, grafica, SSD, batteria | 63, 61, 41, 31 °C |
| Ventole (2) e consumo del Mac | 2314 e 2494 giri/min, 26 W |
| Memoria spostata su disco | 4,5 GB |
| I 5 programmi più attivi, con la % di tutto il Mac | "Google Chrome" 5, "next-server · Nome progetto" 16 (nomi fino a 32 caratteri) |
| Andamento dell'ultima mezz'ora, un punto al minuto | processore (%) e temperatura (°C), fino a 30 punti; meno se l'app è appena partita |

## 2. Cosa serve progettare

1. **Dove sta.** Per esempio una terza scheda nella pagina Computer ("Stato · Monitor · Comandi"). Oggi "Stato" mostra già processore e memoria: si ripetono o si spostano?
2. **Cosa si legge per primo.** La domanda di Valerio è "sta sforzando? chi è?".
3. **L'andamento.** Un grafico di processore e uno di temperatura, oppure uno solo che cambia al tocco. Mai due scale sullo stesso grafico.
4. **"Apri sul Mac"**: un pulsante che apre Monitor Mac sullo schermo del Mac. Il Mac risponde in circa 0,2 s; valgono gli stati "in corso" e "non riuscito" della SPEC_CONTROLLO_MAC. Da non abbinato non si può usare.
5. **La Home.** L'avviso "Fa caldo" / "Processore al massimo" può dire anche chi è ("Chrome 54%")? Il tocco su quell'avviso apre direttamente il Monitor?
6. **Stati:** normale, attenzione, critico; Monitor Mac chiusa mentre il Mac è raggiungibile (arrivano solo i dati di prima); scheda non abbinata (niente dati del monitor); storico ancora corto; Mac non raggiungibile (come oggi).

## 3. Vincoli tecnici

- Come sempre: niente animazioni, sfumature larghe o trasparenze, fondi scuri, RGB565, zone da toccare di almeno 56 px.
- **RAM interna:** ne restano circa 30 KB. Un grafico va bene come `lv_chart` o `lv_line` con al massimo 30 punti e senza riempimento; si ridisegna una volta al minuto. Meglio non più di 2 grafici insieme.
- Le scritte si aggiornano ogni 5 secondi e si ridisegnano solo se cambiano.
- Icone già presenti: processore, memoria, disco, termometro, portatile, desktop. Ventola e fulmine andrebbero generate.
