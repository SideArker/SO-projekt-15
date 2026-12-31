# Roadmap

## 1. Przygotowanie projektu
- [x] Utworzenie repozytorium GitHub.
- [x] Przygotowanie struktury katalogów i Makefile.
- [x] Przygotowanie podstawowej konfiguracji

## 2. Implementacja mechanizmów
- [x] Pamięć dzielona: przechowywanie wspólnych danych.
- [x] Semafory: synchronizacja dostępu do zasobów.
- [x] Kolejki komunikatów: komunikacja między procesami.
- [x] Obsługa błędów i usuwanie zasobów.

## 3. Uruchamianie procesów
- [x] Implementacja procesu głównego.
- [x] Tworzenie procesów za pomocą fork() i exec().
- [x] Przygotowanie procesów: Kierownik, Rezerwacja, Kasa, Pracownik obsługi i Klient.
- [x] Kontrolowanie liczby procesów i ich zakończenia.

## 4. Inicjalizacja wypożyczalni
- [x] Utworzenie pięciu punktów W1-W5.
- [x] Losowe generowanie pojazdów w sześciu klasach.
- [x] Kontrolowanie limitów liczby samochodów.
- [x] Implementacja stanów i lokalizacji pojazdów.

## 5. Podstawowa obsługa klientów
- [x] Generowanie klientów w losowych odstępach czasu.
- [x] Losowanie parametrów klientów i wielkości grup.
- Weryfikacja wymagań stawianych kierowcom.
- Wyszukiwanie i przydzielanie dostępnych pojazdów.
- Zabezpieczenie przed podwójnym przydzieleniem samochodu.

## 6. Obsługa zwrotów
- Symulowanie czasu wynajmu.
- Zwracanie pojazdów w różnych punktach.
- Sporządzanie protokołów odbioru i zwrotu.
- Symulowanie sprzątania pojazdów.
- Wykluczanie uszkodzonych samochodów z dalszego wynajmu.

## 7. System rezerwacji
- Tworzenie rezerwacji na określony przedział czasu.
- Zapobieganie konfliktom rezerwacji.
- Przydzielanie pojazdów tej samej lub wyższej klasy.
- Przekierowywanie klientów do innych punktów.

## 8. System płatności
- Przygotowanie cennika.
- Pobieranie i zwracanie kaucji.
- Naliczanie kosztów wynajmu i dodatkowych opłat.
- Rozliczanie uszkodzeń oraz brakującego paliwa.

## 9. Obsługa poleceń kierownika
- Sygnał 1 - zamknięcie wybranego punktu.
- Sygnał 2 - wyłączenie systemu rezerwacji.
- Sygnał 3 - awaryjny zwrot wszystkich pojazdów.
- Bezpieczne wygaszanie symulacji.

## 10. Logowanie i interfejs
- [x] Synchronizacja zapisu zdarzeń do plików tekstowych.
- Wyświetlanie aktualnego stanu wypożyczalni.
- Przygotowanie panelu sterowania kierownika.
- Podsumowanie przebiegu symulacji.

## 11. Testowanie
- Testy współbieżnego dostępu do pojazdów.
- Testy rezerwacji i przekierowywania klientów.
- Testy wszystkich sygnałów kierownika.
- Testy obciążeniowe i wykrywanie zakleszczeń.
- Sprawdzenie poprawności zwalniania zasobów.
- Kompilacja i uruchomienie na serwerze Torus.

## 12. Dokumentacja końcowa
- Opis architektury i założeń projektowych.
- Pseudokody najważniejszych algorytmów.
- Opis testów i ich wyników.
- Odnośniki do istotnych fragmentów kodu na GitHubie.
- Przygotowanie raportu PDF.