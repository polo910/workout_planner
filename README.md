# Workout Planner

Prosta aplikacja desktopowa w C++ i Qt 6 do zapisywania treningów na siłowni i śledzenia postępów. Projekt z I semestru studiów.

![Wykresy postępów](docs/wykresy.png)

## Co potrafi

- konta użytkowników z logowaniem
- dodawanie treningów: data, godziny, ćwiczenia, powtórzenia i ciężar
- wykresy ciężaru i powtórzeń dla każdego ćwiczenia
- łączny czas spędzony na siłowni
- historia treningów
- własne ćwiczenia

## Pobranie (Windows)

Gotowy program jest w [Releases](https://github.com/polo910/workout_planner/releases/latest): pobierz `workout_planner_windows.zip`, rozpakuj cały folder i uruchom `workout_planner.exe`. Nie trzeba instalować Qt.

## Budowanie ze źródeł

Potrzebne są Qt 6 z modułem **Qt Charts** (w instalatorze Qt trzeba go osobno zaznaczyć) i CMake 3.16 lub nowszy.

### Qt Creator

1. `git clone https://github.com/polo910/workout_planner.git`
2. Otwórz plik `CMakeLists.txt` w Qt Creatorze i wybierz zestaw z Qt 6.
3. Uruchom (Ctrl+R).

### Konsola (Linux)

Na Ubuntu 24.04:

```
sudo apt install build-essential cmake qt6-base-dev qt6-charts-dev libgl1-mesa-dev
git clone https://github.com/polo910/workout_planner.git
cd workout_planner
cmake -B build
cmake --build build
./build/workout_planner
```

### Testy

```
cmake -B build -DBUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

GitHub Actions uruchamia je przy każdym pushu na Linuksie i Windowsie.

## Gdzie są dane

Aplikacja nie używa bazy danych, wszystko zapisuje w plikach tekstowych w folderze `userData` obok programu. Folder tworzy się sam przy pierwszym uruchomieniu, a hasła są zapisywane jako hash SHA-256 z solą.

## Struktura

- `mainwindow` - logowanie
- `hub` - zakładanie konta
- `body` - główne okno z wykresami
- `workout` - dodawanie treningu
- `dialog` - dodawanie własnego ćwiczenia
- `history` - historia treningów
- `storage` - czytanie i zapisywanie plików
- `tests` - testy klikające po oknach aplikacji
