# Symulacja Przepływu Cieczy Lepkiej (Poiseuille Flow)

Projekt implementuje numeryczne rozwiązanie zagadnienia przepływu cieczy lepkiej w rurze oraz wokół przeszkody, bazując na równaniach Naviera-Stokesa sformułowanych dla funkcji prądu ($\psi$) i wirowości ($\zeta$).

## 🚀 Funkcje Projektu

* **Modelowanie 2D**: Rozwiązywanie stacjonarnego przepływu płynu metodą relaksacji.
* **Analiza Przeszkód**: Symulacja wpływu przeszkody w kanale na profil prędkości i rozkład wirowości.
* **Wizualizacja**: Skrypty w Pythonie generujące mapy konturowe (streamlines), profile prędkości oraz rozkłady wirowości.
* **Hybrydowa Architektura**: Rdzeń obliczeniowy napisany w **C++**, analiza danych w **Pythonie**.

## 🔬 Teoria i Metodyka

Projekt opiera się na rozwiązaniu układu równań eliptycznych:
1.  Równanie Poissona dla funkcji prądu: $\nabla^2 \psi = -\zeta$
2.  Równanie transportu wirowości w stanie stacjonarnym.

Rozwiązanie znajdowane jest iteracyjnie za pomocą **metody relaksacji** na siatce prostokątnej o wymiarach $251 \times 81$.

## 📂 Struktura Projektu

### Rdzeń C++ (Obliczenia)
* `poiseuille.h/cpp` – Klasa bazowa zarządzająca siatką, warunkami brzegowymi i algorytmem relaksacji.
* `zad1.cpp` – Przepływ laminarny w prostym kanale (weryfikacja z rozwiązaniem analitycznym).
* `zad2.cpp` – Analiza przepływu przy różnych wartościach natężenia $Q$ (od -1 do -400).
* `zad3.cpp` – Specyficzne warunki brzegowe i modelowanie przepływu z przeszkodą.

### Python (Wizualizacja)
* `plot_zad1.py` – Porównanie wyników numerycznych z teorią.
* `plot_zad2.py` – Generowanie map konturowych $\psi$, $u$, $v$ dla różnych parametrów $Q$.
* `plot_zad3.py` – Wizualizacja opływu przeszkody.

## 🛠 Kompilacja i Uruchomienie

Projekt zawiera plik `Makefile`, który automatyzuje proces budowania i generowania wykresów.

### Wymagania:
* Kompilator `g++`
* Python 3 z bibliotekami: `numpy`, `matplotlib`, `pandas`

### Komendy:
Kompilacja i uruchomienie konkretnego zadania (np. zadania 1):
```
make zad1_plot
```

## 📊 Przykładowe Wyniki
Dzięki skryptom wizualizacyjnym generowane są:
* Linie prądu: Pokazujące trajektorie cząstek płynu.
* Mapy prędkości ($u, v$): Ilustrujące profil prędkości (paraboliczny w prostym kanale).
* Rozkład wirowości ($\zeta$): Pokazujący obszary, w których powstają wiry (szczególnie przy krawędziach przeszkód).
