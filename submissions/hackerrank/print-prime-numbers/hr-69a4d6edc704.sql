WITH RECURSIVE numbers AS (
  SELECT 2 AS num
  UNION ALL
  SELECT num + 1 FROM numbers WHERE num + 1 <= 1000
),
primes AS (
  SELECT num FROM numbers n
  WHERE NOT EXISTS (
    SELECT 1 FROM numbers d
    WHERE d.num < n.num AND d.num > 1 AND n.num % d.num = 0
  )
)
SELECT GROUP_CONCAT(num ORDER BY num SEPARATOR '&') AS prime_list FROM primes;
