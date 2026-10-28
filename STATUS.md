# Stato — 2026-10-28, XEM8305

Decisione adottata: Opal Kelly XEM8305-AU15P è il target principale; altri target
accantonati. Variante, revisione fisica e vincoli restano da congelare dopo verifica.
Nessun acquisto. Vedere docs/XEM8305_DECISION.md e docs/XEM8305_CARRIER.md.

Implementato e preservato: libreria C17, CSPRNG OS, diagnostica seriale storica,
FIR C/VHDL, CRC VHDL, monitor sperimentale e UART/packetizer. Nuovo eb_accel.h ABI v1
con handle opachi e backend CPU e simulatore espliciti; FIR a stato persistente,
limite richieste, nessun fallback hardware implicito; CRC-32 incrementale, conteggio
byte uint64 e istogramma streaming. Simulatore software usa lo stesso riferimento C;
non è una simulazione USB né una stima di tempi FPGA. L'equivalenza HDL è separata.

Prove eseguite in questo incremento su macOS arm64:
- build Release e install CMake; 3/3 CTest passati;
- 6/6 test Python (PTY e simulatore) passati;
- GHDL: FIR contro C su 4.096 cicli, CRC, monitor e UART/packetizer passati;
- sintesi generica GHDL FIR/CRC/monitor riuscita;
- nuovi sorgenti C verificati anche con -Wall -Wextra -Werror.
Log in evidence/xem8305-*.log. GHDL emette avvisi di versione minima macOS al link;
le simulazioni terminano correttamente. Non sono report timing AU15P.

Ricerca ufficiale: manuale, AXX lifecycle, due speed grade IP, pinout, alimentazione,
SDK/licenze/esempi e toolchain controllati online. Download bitfile XEM8305 elencato
ma HTTP 403 al prelievo diretto; SDK richiede accesso approvato. Nessuna prova SDK.

Aperti: adattatore FrontPanel SDK (attualmente UNAVAILABLE), protocollo/capability
immagine e pipe/FIFO, loopback/error injection/reconnect del dispositivo, top/XDC,
Vivado su host supportato, timing/risorse/potenza vendor, schema/layout carrier,
verifica assieme/termica, hardware e benchmark completo CPU→USB→FPGA→USB→CPU.
Lo studio carrier/chassis è preliminare, non un progetto pronto per fabbricazione.
Nessun dato fisico/accelerazione/entropia/certificazione dichiarato. OS random default.
