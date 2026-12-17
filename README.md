# Analizator Dysku 2.0

Desktopowa aplikacja dla Windows do przeglądania zawartości wybranego katalogu lub dysku. Zlicza pliki i rozmiary, prezentuje największe pliki, pokazuje drzewo katalogów i udostępnia opcjonalne rekomendacje porządkowania z Google Gemini.

## Funkcje

- skanowanie wskazanego katalogu wraz z podkatalogami, także ukrytymi i systemowymi;
- podsumowanie liczby plików, folderów i łącznego rozmiaru;
- lista 100 największych plików oraz tabela wszystkich znalezionych plików;
- eksplorator katalogów z możliwością rozwijania podfolderów;
- przerwanie skanowania;
- opcjonalna analiza nazw/ścieżek plików przez Gemini z kategoriami `JUNK`, `MAYBE` i `KEEP`;
- ręczne usuwanie wybranych plików lub folderów po potwierdzeniu.

## Wymagania

- Windows 10 lub nowszy;
- CMake 3.16 lub nowszy;
- Qt 6 (Core, Gui, Widgets, Network) albo zgodny Qt 5;
- MinGW zgodny z używanym zestawem Qt;
- Ninja.

Do budowania i uruchamiania nie jest potrzebny Qt Creator. Do funkcji AI potrzebny jest klucz API Google Gemini i połączenie z internetem. Bez klucza skanowanie oraz lokalne podsumowania nadal działają.

## Budowanie bez Qt Creatora

Uruchom `build.bat` dwuklikiem, aby zbudować wersję Release, albo w terminalu z katalogu projektu:

```bat
build.bat release
build.bat debug
```

Plik wykonywalny powstanie w `build\standalone\release\DiskAnalyzer.exe` albo `build\standalone\debug\DiskAnalyzer.exe`. Skrypt domyślnie korzysta z:

- Qt: `C:\Qt\6.10.2\mingw_64`;
- CMake: `C:\Qt\Tools\CMake_64\bin`;
- Ninja: `C:\Qt\Tools\Ninja`;
- MinGW: `C:\Qt\Tools\mingw1310_64`.

Jeśli narzędzia są w innych lokalizacjach, ustaw zmienne środowiskowe przed budowaniem:

```bat
set "QT_DIR=D:\Qt\6.10.2\mingw_64"
set "CMAKE_DIR=D:\Qt\Tools\CMake\bin"
set "NINJA_DIR=D:\Qt\Tools\Ninja"
set "MINGW_DIR=D:\Qt\Tools\mingw1310_64"
build.bat release
```

`QT_DIR` powinien wskazywać katalog zestawu Qt zawierający `lib\cmake\Qt6\Qt6Config.cmake`, a `MINGW_DIR` — kompilator używany do zbudowania tego Qt. `build.bat` sprawdza obecność wymaganych programów i pokazuje komunikat, jeśli nie może ich znaleźć.

## Uruchamianie

Uruchom `run.bat`. Jeśli plik wykonywalny nie istnieje, skrypt najpierw wywoła `build.bat`, a następnie uruchomi aplikację. Możesz wybrać konfigurację:

```bat
run.bat release
run.bat debug
```

Skrypt ustawia `PATH`, aby aplikacja znalazła biblioteki DLL Qt oraz MinGW na komputerze deweloperskim. Sam plik `.exe` nie jest samodzielną paczką dla innego komputera. Do dystrybucji trzeba przygotować biblioteki Qt (np. przez `windeployqt`) i wymagane biblioteki runtime MinGW.

## Korzystanie z aplikacji

1. Wskaż katalog lub dysk do zeskanowania i wybierz **Skanuj**.
2. Poczekaj na zakończenie albo przerwij skanowanie przyciskiem **Zatrzymaj**.
3. Przejrzyj zakładki z podsumowaniem, eksploratorem i pełną tabelą plików.
4. Opcjonalnie otwórz zakładkę asystenta AI, wklej klucz Gemini i rozpocznij analizę.

Aplikacja przekazuje do Gemini maksymalnie 1000 największych ścieżek plików. Nie wysyła zawartości plików, ale same nazwy i ścieżki mogą ujawniać prywatne informacje. Sprawdź je przed użyciem AI. Klucz API jest wpisywany w maskowane pole tekstowe i aplikacja nie zapisuje go do ustawień.

## Ostrożnie z usuwaniem

Funkcje usuwania kasują wybrane elementy z dysku. Usuwanie folderu jest rekurencyjne. Rekomendacje AI mogą być błędne — przed potwierdzeniem sprawdź każdy zaznaczony element i zachowaj kopię ważnych danych.

## Ograniczenia

- skan obejmuje metadane plików dostępne dla konta uruchamiającego program; brak uprawnień może ograniczyć wyniki;
- AI analizuje wyłącznie listę ścieżek i nie zna zawartości plików;
- rekomendacja `JUNK` nie gwarantuje, że plik można bezpiecznie usunąć;
- aplikacja jest zbudowana pod Windows i zestaw Qt/MinGW.

## Struktura projektu

- `main.cpp` — punkt wejścia;
- `mainwindow.*` — interfejs i przebieg operacji;
- `scanner.*` — skanowanie plików w wątku roboczym;
- `filetablemodel.*` — tabela wyników;
- `aianalyzer.*` — komunikacja z Gemini;
- `stylesheet.h` — styl interfejsu;
- `CMakeLists.txt` — konfiguracja kompilacji;
- `build.bat`, `run.bat` — budowanie i uruchamianie bez Qt Creatora.
