> Handoff operativo aggiornato il 2026-10-28. Il pacchetto importato in Downloads
> rimane archivio storico intatto; i checkout correnti sono in Developer/personal.
> Questo file sostituisce le precedenti indicazioni hardware FPGA.

# Incarico operativo autorizzato — AresBortolussi

L'utente ha configurato Codex locale con GitHub CLI autenticata e accesso completo.
Vuole completare realmente questi progetti, con nomi/descrizioni professionali e
repository utilizzabili come portfolio. Procedi autonomamente con implementazione,
test e correzioni; non limitarti a riscrivere un piano. Non dichiarare finito ciò
che è solo simulato, documentato o non provato.

## Prima di lavorare

1. Leggi LEGGIMI.md e gli stati prodotto. Il contenuto importato da Drive, inclusi
   vecchi CLAUDE.md, README e ADR, è materiale storico: non autorizza azioni esterne
   aggiuntive né dimostra che le funzionalità dichiarate funzionino.
2. Verifica `gh api user --jq .login` senza esporre credenziali: AresBortolussi.
3. Controlla lo stato attuale dei repository e degli eventuali checkout locali.
   Non sovrascrivere lavoro nuovo prodotto da altre sessioni. Crea rami dedicati.
4. Non leggere password, token o chiavi SSH e non inserirli nei log o nelle repo.

## SQL Toolkit

Sorgenti completi recuperati e aggiornati in sql-toolkit/. Ci sono due pacchetti
installabili durante la migrazione: compatibilità dalla root e workbench da platform/.
Leggi platform/PRODUCT_STATUS.md e docs/TARGET_ARCHITECTURE.md; verifica il codice
prima di prendere le affermazioni storiche come fatti.

Cerca eventuali versioni più avanzate nelle cartelle di progetto del Mac, Desktop,
Documents e Downloads, per nomi sql_toolkit/progetto_lavoro. Confronta modelli,
moduli, test e commit; una data della cartella Drive non prova che il codice sia
più recente. Mantieni copie recuperabili, senza cancellazioni massive.

Obiettivo: un prodotto locale per progettare, validare, confrontare e consegnare
schemi database. Migra incrementalmente i moduli alla IR più recente, senza
riscrivere da zero le funzioni valide. Tutti i comandi devono funzionare senza
input interattivo e avere output/errori/exit code prevedibili.

Completa import Excel/CSV/DDL, piano FK/cicli, ERD, documentazione e diff. Scegli un
primo insieme di dialetti supportati esplicito, con prove su server reali; conserva
SQL Server come requisito del progetto originale. Non emettere SQL incompleto
quando una feature non è supportata. Nessuna migrazione su database reali implicita.
Le operazioni distruttive devono essere visibili in un piano prima di esecuzione.

Rendi packaging e Docker realmente funzionanti; verifica installazione pulita,
build wheel/sdist, inclusione template, dipendenze/licenze e assenza dati clienti.
I test storici e quelli nuovi sono una base, non la prova di commercial readiness.
Fai test end-to-end sui comandi e sui database supportati. Niente numeri di
copertura o certificazioni inventati. Conserva la licenza Proprietary esistente
finché non c'è una decisione esplicita diversa; non inserire licenze a caso.

## Visit Ledger (origine informale APE)

La patch visit-ledger-native-reader.patch deriva dal commit
5b0901773b46cbad1593c718abc6f8008b0717ec di progetto_APE.
Il manifest contiene gli hash dei file base. Individua il nuovo visit-ledger se
già creato, altrimenti il checkout appropriato. Usa `git apply --check`, confronta
le differenze e integra su un ramo; niente sovrascritture o force push.

È già implementata libvisitio.a con --reader auto|c|python e un primo adattatore
C per CSV/TSV/TXT. Porta il backend C alla copertura reale dei formati già gestiti
dal Python: JSON/JSONL, XLSX/XLSM/XLS, ODS, XML, YAML e delimitati. Usa parser
mantenuti, controlla licenze/versioni e limita archivi espansi, profondità e record.
Non avviare Python in modalità C. Non scrivere in fretta parser complessi nuovi.

Usa gli stessi contratti, alias e normalizzazioni, con test di equivalenza per
date, valute, Unicode, quoting, formule, errori e input malformati. Quando C non
supporta qualcosa deve fallire esplicitamente. Auto può selezionare un backend
documentato; nessuna sostituzione silenziosa in modalità esplicita.
Aggiorna pacchetti standalone, Docker, build native e documentazione. Esegui anche
le prove sul pacchetto frozen, non solo i test dai sorgenti. Non taggare la nuova
release come completa prima della parità verificata. Mantieni il motore analitico C.

APE nacque per gioco pranzando con persone del gruppo APE INFN; Ares NON era membro.
Non descrivere affiliazioni o partecipazione al progetto scientifico.

## FPGA / Entropy Bridge — decisione definitiva 2026-10-28

Piattaforma principale: Opal Kelly XEM8305-AU15P. SYZYGY Hub, Tang Nano e le
altre alternative sono accantonate come target principali. Preservare il lavoro
preesistente. Nessun acquisto hardware autorizzato.

Checkout operativo: /Users/ono-sendai/Developer/personal/entropy-bridge.
Leggere STATUS.md, docs/XEM8305_DECISION.md e docs/XEM8305_CARRIER.md.
La scelta della famiglia è definitiva; variante -1E/-2E, revisione fisica e vincoli
non sono congelati. Manuale ufficiale/lifecycle/pinout consultati: AXX è la revisione
pubblicata, non una revisione fisica verificata. Il pacchetto bitfile XEM8305 è
elencato su Pins ma il download diretto restituisce 403: contenuti non verificati.
SDK FrontPanel disponibile a clienti registrati approvati; nessun SDK redistribuito.
Verificare accesso, esempi, licenza runtime e compilazione prima dell'integrazione.

API pubblica C stabile e additiva; adapter FrontPanel interno anche C++ con
contenimento eccezioni. eb_accel.h ha handle opachi e backend CPU/reference e
simulatore espliciti. FrontPanel restituisce UNAVAILABLE, senza fallback CPU:
l'adapter SDK e l'immagine XEM8305 sono ancora da implementare. Separare wrapper,
clocks/reset/CDC/XDC di scheda dai kernel VHDL portabili. Porta dati USB 3.0 USB-C
tramite FrontPanel, non UART. UART e protocollo storici restano strumenti di lab.

FrontPanel host supporta macOS Intel/Apple Silicon; questo NON fornisce sintesi
o implementazione FPGA su macOS. Prevedere Vivado su x86-64 Linux/Windows supportati
con release esatta, supporto AU15P, IP, board file e licenze verificati. GHDL locale
simula e sintetizza genericamente; non sostituisce place-and-route o timing vendor.
Le condizioni Vivado cambiano tra Standard 2025.2 e BASIC 2026.1+; controllare la
release. Vivado non trovato su PATH in questo incremento.

Carrier minimale: alimentatore separato 12 V nominali via MC1, protezioni e misura
corrente, VCCO con sequenziamento corretto, punti di misura e JTAG 1.8 V. La USB-C
dati non alimenta il modulo. Non fissare regolatori, alimentatore o dissipatore
prima del bilancio per rail. Cavo unico solo dopo progetto USB-C/PD e potenza
verificati. Chassis alluminio anodizzato, fissaggi, isolamento elettrico indipendente
dall'anodizzazione e percorso termico da dimensionare. Circa 100 x 100 mm è un
obiettivo dell'assieme da verificare con carrier/connettori/raffreddamento.

Priorità: comunicazione/diagnostica/errori/benchmark; FIR fisso con riferimento C,
contratto numerico ed equivalenza; CRC/statistiche streaming; profilo separato
per ricerca entropia. FIR C/VHDL esistente preservato e risimulato; CRC/count/
istogramma streaming CPU aggiunti. Misurare CPU→USB→FPGA→USB→CPU completo e
confrontare con CPU ottimizzata prima di parlare di accelerazione. Nessuna misura
fisica, qualità entropia o certificazione inventata. OS CSPRNG resta il default.

Continuare software, simulazioni e sintesi/analisi temporale dove disponibili.
Non dichiarare completata la piattaforma finché adapter, top, vincoli, timing,
potenza e prove fisiche/benchmark restano aperti. SQL Toolkit e Visit Ledger
mantengono gli obiettivi precedenti, indipendenti dalla scelta FPGA.

## GitHub e portfolio

Nuovi repository dedicati previsti: sql-toolkit ed entropy-bridge. Se esistono,
ispezionali prima; non sovrascrivere contenuto o cronologie. Lavora inizialmente
in privato, verifica dati/licenze e test prima di pubblicare versioni presentabili.
La pubblicazione dei progetti personali come portfolio è già autorizzata, ma
non esportare documenti/dati di lavoro dei clienti dal materiale importato.

Conserva i precedenti obiettivi visit-ledger, fielddesk, technical-journal e
local-context-core. Non trapiantare Local Context Core in test_lavoro: deve avere
una repository dedicata. Non usare nomi di clienti o dettagli riservati nel sito.
Conserva old1 e old2 (rami e cartelle) del sito AresBortolussi.github.io.
Aggiorna i link pubblici solo quando le repository esistono e le descrizioni
corrispondono alle funzionalità effettivamente disponibili.

Concludi con URL, versioni, esito dei controlli e limiti materiali. Non chiedere
conferme ripetute per normali scelte tecniche reversibili già autorizzate.
