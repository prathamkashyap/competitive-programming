# SQL & MySQL Cheat Sheet

Quick reference for SQL/MySQL queries across HackerRank and technical interviews.

---

## Execution Order

Logical query evaluation order (differs from written order):

```
FROM / JOIN -> WHERE -> GROUP BY -> HAVING -> SELECT -> DISTINCT -> ORDER BY -> LIMIT
```

- Filter individual rows in `WHERE`; filter grouped aggregates in `HAVING`.
- Window functions run during the `SELECT` phase (after `GROUP BY` and `HAVING`).

---

## Joins

| Join Type | Keeps |
| :--- | :--- |
| `INNER JOIN` | Only matching rows from both tables |
| `LEFT JOIN` | All rows from left table + matching right rows (`NULL` otherwise) |
| `RIGHT JOIN` | All rows from right table + matching left rows |
| `CROSS JOIN` | Cartesian product ($M \times N$ rows) |
| Self Join | Table joined to itself using aliases (e.g., employee-manager, consecutive days) |

Anti-join pattern (find rows in `A` with no match in `B`):

```sql
SELECT a.id
FROM table_a a
LEFT JOIN table_b b ON a.id = b.a_id
WHERE b.a_id IS NULL;
```

---

## Window Functions (`OVER (...)`)

```sql
SELECT
    dept,
    name,
    salary,
    ROW_NUMBER() OVER (PARTITION BY dept ORDER BY salary DESC) AS row_num,
    RANK()       OVER (PARTITION BY dept ORDER BY salary DESC) AS rnk,
    DENSE_RANK() OVER (PARTITION BY dept ORDER BY salary DESC) AS dense_rnk,
    LAG(salary, 1)  OVER (PARTITION BY dept ORDER BY salary DESC) AS prev_salary,
    LEAD(salary, 1) OVER (PARTITION BY dept ORDER BY salary DESC) AS next_salary
FROM employees;
```

- `ROW_NUMBER()`: strictly unique `1, 2, 3, 4` even on ties.
- `RANK()`: ties share rank and leave gaps (`1, 2, 2, 4`).
- `DENSE_RANK()`: ties share rank with no gaps (`1, 2, 2, 3`) — ideal for *Nth highest salary per group*.
- Running total: `SUM(amount) OVER (PARTITION BY user_id ORDER BY created_at ROWS BETWEEN UNBOUNDED PRECEDING AND CURRENT ROW)`.

---

## CTEs & Conditional Aggregation

```sql
WITH ranked AS (
    SELECT
        user_id,
        score,
        DENSE_RANK() OVER (ORDER BY score DESC) AS rnk
    FROM submissions
)
SELECT user_id, score
FROM ranked
WHERE rnk <= 3;
```

Conditional counts in a single scan:

```sql
SELECT
    platform,
    COUNT(*) AS total,
    SUM(CASE WHEN verdict = 'Accepted' THEN 1 ELSE 0 END) AS accepted_count
FROM submissions
GROUP BY platform;
```

---

## Null Handling & String/Date Helpers

- `COALESCE(a, b, 0)`: returns first non-`NULL` argument.
- `NULLIF(a, b)`: returns `NULL` if `a = b` (prevents division by zero: `x / NULLIF(y, 0)`).
- `LEFT(s, k)`, `RIGHT(s, k)`, `SUBSTRING(s, pos, len)`, `LOWER(s)`, `LENGTH(s)`.
- `DATEDIFF(d1, d2)` / `DATE_ADD(d, INTERVAL 1 DAY)` for consecutive-day streak problems.
- Always use `IS NULL` / `IS NOT NULL` (never `= NULL`).

---

[← Back to Notes](../README.md)
