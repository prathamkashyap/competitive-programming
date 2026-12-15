SELECT h.hacker_id, h.name, COUNT(c.challenge_id) as challenges_created
FROM Hackers h
JOIN Challenges c ON h.hacker_id = c.hacker_id
GROUP BY h.hacker_id, h.name
HAVING challenges_created = (SELECT MAX(challenge_count) FROM (
    SELECT COUNT(challenge_id) as challenge_count
    FROM Challenges
    GROUP BY hacker_id
) as max_challenges)
OR challenges_created IN (
    SELECT challenge_count
    FROM (
        SELECT COUNT(challenge_id) as challenge_count
        FROM Challenges
        GROUP BY hacker_id
    ) as counts
    GROUP BY challenge_count
    HAVING COUNT(challenge_count) = 1
)
ORDER BY challenges_created DESC, h.hacker_id;
