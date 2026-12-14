-- Самостійна робота 6, варіант 22
-- таблиця songs (id integer, genres text, name text)
-- індекс GIN на to_tsvector('simple', genres)

DROP TABLE IF EXISTS songs;
DROP TABLE IF EXISTS songs_idx;

-- 1. таблиця на 1 000 000 рядків
CREATE TABLE songs (id integer, genres text, name text);

-- setseed, щоб при кожному запуску були ті самі дані
SELECT setseed(0.22);

-- у кожної пісні 3 жанри-теги з tag0 ... tag9999
INSERT INTO songs (id, genres, name)
SELECT i,
       'tag' || floor(random() * 10000)::int || ' ' ||
       'tag' || floor(random() * 10000)::int || ' ' ||
       'tag' || floor(random() * 10000)::int,
       'song ' || i
FROM generate_series(1, 1000000) AS i;

-- 2. така сама таблиця з індексом
CREATE TABLE songs_idx AS SELECT * FROM songs;
CREATE INDEX songs_idx_genres_gin ON songs_idx USING GIN (to_tsvector('simple', genres));

ANALYZE songs;
ANALYZE songs_idx;

-- скільки рядків має знайти запит
SELECT count(*) FROM songs WHERE genres LIKE '%tag4642%';

-- 3. запит до таблиці без індексу
EXPLAIN ANALYZE
SELECT * FROM songs
WHERE to_tsvector('simple', genres) @@ to_tsquery('simple', 'tag4642');

-- запит до таблиці з індексом
EXPLAIN ANALYZE
SELECT * FROM songs_idx
WHERE to_tsvector('simple', genres) @@ to_tsquery('simple', 'tag4642');
