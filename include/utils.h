#ifndef UTILS_H
#define UTILS_H

// Konwersja liczby nieujemnej z walidacją: -1 oznacza błąd
int parse_argument(const char *argument);

// Losowa liczba z przedziału [min, max]
int random_range(int min, int max);

// Zwraca 1 z podanym prawdopodobieństwem (0-100%)
int random_chance(int percent);

// Usypia proces na n milisekund
void sleep_ms(int ms);

#endif