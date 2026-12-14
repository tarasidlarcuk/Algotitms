# Lab3 — Дерева пошуку

Самостійна робота 3, варіант 22. Види дерев: splay tree, left-leaning red-black tree.

- А: знайти середнє арифметичне ключів дерева T
- Б: видалити з дерева T усі ключі, кратні числу M
- В: перевірити, чи містять дерева T1 і T2 однакові набори ключів
- Г: перетворити left-leaning red-black tree на 2-3 tree й вивести обидва дерева

Файли:
- `Utils.h` — вузол, повороти, виведення дерева таблицею
- `Splay.h` — splay tree
- `RedBlack.h` — left-leaning red-black tree
- `Tree23.h` — 2-3 tree з red-black tree
- `main.cpp` — завдання А–Г

Введення: кількість і ключі T1, кількість і ключі T2, число M.

## Запуск

```
g++ -std=c++17 main.cpp -o main
./main < input.txt
```

Результат роботи програми — у файлі `output.txt`.
