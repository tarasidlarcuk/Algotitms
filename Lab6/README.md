# Lab6 — Індекс GIN у PostgreSQL

Самостійна робота 6, варіант 22.

- Таблиця: `songs (id integer, genres text, name text)`, 1 000 000 рядків
- Індекс: GIN на `to_tsvector('simple', genres)` (таблиця `songs_idx`)
- Запит: `SELECT * FROM songs WHERE to_tsvector('simple', genres) @@ to_tsquery('simple', 'tag4642');`

Файли:
- `lab6.sql` — створення таблиць, індексу і запити з `EXPLAIN ANALYZE`
- `plan_songs.txt` — план запиту до таблиці без індексу
- `plan_songs_idx.txt` — план запиту до таблиці з індексом

| таблиця | вузол, що читає таблицю | Execution Time |
|---|---|---|
| songs | Parallel Seq Scan on songs | 1026.976 ms |
| songs_idx | Bitmap Heap Scan on songs_idx | 0.530 ms |

Запит до таблиці з індексом виконується приблизно в 1938 разів швидше.

## Запуск

Відкрити `lab6.sql` у pgAdmin (Query Tool) і виконати.
