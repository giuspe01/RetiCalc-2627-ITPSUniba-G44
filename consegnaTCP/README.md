# Consegna TCP - Gruppo G44

Giuseppe Petronella

Sistema operativo: Windows 11

Ambiente di sviluppo: Eclipse CDT con compilatore MinGW (gcc)

## Contenuto

- `serverTCP_G44`: progetto Eclipse del server (`server.c`, `protocol.h`)
- `clientTCP_G44`: progetto Eclipse del client (`client.c`, `protocol.h`)

Su Windows bisogna collegare la libreria `ws2_32` (già impostata nei progetti Eclipse).

## Esecuzione

1. Avviare il server: usa la porta 60000, oppure quella passata come argomento
2. Avviare il client e inserire IP e porta del server (es. `127.0.0.1` e `60000`)
3. Inserire tre numeri interi: il server risponde con n1+n2-n3, oppure con QUIT se il risultato è 100
