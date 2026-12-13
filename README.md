# 15 Puzzle

Консольная игра «Пятнашки» на C++17 для Linux и Windows.

## Управление
* **WASD / Стрелки** — движение курсора или сдвиг кубика
* **Enter** — выбрать / отпустить кубик
* **R / К** — новая игра
* **Esc** — выход

## Запуск

### Linux
```bash
git clone https://github.com/truman63/15puzzle.git
cd 15puzzle
make run
```

### Windows (MinGW)
> **Важно:** для плавной отрисовки без задержек запускайте игру в **Windows Terminal** или **CMD** (в классическом окне PowerShell посимвольный вывод рамок работает медленно).

```powershell
git clone https://github.com/truman63/15puzzle.git
cd 15puzzle
g++ -std=c++17 main.cpp Game.cpp ConsoleUI.cpp -o puzzle.exe
.\puzzle.exe
```
