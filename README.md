# Digital Reklamskylt (C++)

Ett objektorienterat C++ program som simulerar en digital reklamskylt där olika kunder visas baserat på hur mycket de har betalat (viktat urval), utan att samma kund någonsin visas två gånger i följd.

## Bygginstruktion

Programmet är skrivet i C++17 och använder enbart standardbiblioteket. För att kompilera utan varningar, kör följande kommando i projektmappen:

```bash
g++ -Wall -Wextra -std=c++17 main.cpp Customer.cpp AdDisplay.cpp -o reklam
