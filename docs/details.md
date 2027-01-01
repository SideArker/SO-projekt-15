# Założenia projektowe

## Architektura

- C11, Linux (Torus), osobne procesy uruchamiane przez `fork()` i `exec()`.
- 1 proces główny, 1 kierownik, 1 rezerwacja, 1 kasa, 5 pracowników oraz N klientów.
- Jeden proces klienta reprezentuje grupę 1–9 osób. Samochody nie są procesami.
- Pamięć dzielona (stan), semafory (synchronizacja), kolejki komunikatów (żądania i odpowiedzi).

## Flota i wynajem

- Początkowo 0–5 aut danej klasy na punkt. Limity globalne A/B/C/D/SUV/VAN: 15/15/10/10/8/4.
- Limit lokalny dotyczy tylko inicjalizacji, zwroty mogą zmieniać rozmieszczenie floty.
- Stany auta: `AVAILABLE`, `RESERVED`, `PENDING_PICKUP`, `RENTED`, `CLEANING`, `DAMAGED`.
- Stan `PENDING_PICKUP` blokuje auto na czas weryfikacji kierowcy i płatności (bez trzymania semafora). Przy nieudanym odbiorze auto wraca do `AVAILABLE`.
- Rezerwacje dotyczą klasy i przedziału czasu, nie mogą się nakładać dla tego samego auta.
- Podwyższenie klasy bez dopłaty, z uwzględnieniem liczby miejsc i uprawnień kierowcy. Klasa D jest traktowana jako premium.
- Uszkodzone auto nie wraca do obiegu danego dnia. Szansa uszkodzenia: 3%.
- Kaucje i opłaty rozliczane oddzielnie, kwoty przechowywane w groszach.

## Czas i konfiguracja

- 1 sekunda rzeczywista = 1 godzina symulacji.
- Wynajem z rezerwacją: 1–23 h, bez rezerwacji: 1–24 h.
- Sprzątanie: 15–60 min, obsługa: 6–12 min, przejazd: 15–30 min.
- Stałe symulacji przechowywane są w `include/config.h`.
- Limity, cennik, czasy, prawdopodobieństwa, liczba klientów i ziarno losowania są konfigurowalne przez argumenty programu.
- Jeden symulowany dzień: rozpoczęte zwroty i rozliczenia są doprowadzane do końca.

## Sygnały kierownika

- `SIGRTMIN` – zamknięcie punktu (numer przekazywany przez `sigqueue()`). Zwroty przekierowywane do otwartego punktu.
- `SIGUSR1` – wyłączenie nowych rezerwacji, istniejące pozostają ważne (do uzgodnienia z prowadzącym).
- `SIGUSR2` – wstrzymanie nowych wynajmów, awaryjne zwroty i wygaszenie symulacji.
- Ostatni otwarty punkt nie może zostać zamknięty. Proces rezerwacji nadal obsługuje przekierowania zwrotów.

## Synchronizacja i bezpieczeństwo

- Atomowy przydział samochodu i sprawdzanie otwarcia punktu przy wydaniu oraz zwrocie.
- Brak aktywnego oczekiwania i blokujących operacji pod semaforem.
- Obsługa błędów (`errno`, `perror()`), walidacja parametrów, uprawnienia `0600`.
- `waitpid()` i usunięcie zasobów po zakończeniu procesów.

## Logi i testy

- `logs/simulation.log`: czas, PID, rola, zdarzenie, identyfikatory klienta, auta i punktu.
- Minimum 4 testy funkcjonalne, publiczne repozytorium i raport PDF z linkami do kodu.
