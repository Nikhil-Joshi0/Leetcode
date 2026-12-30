# Write your MySQL query statement below
select b.contest_id, round(count(b.user_id)*100 / (select count(*) from users), 2) AS percentage
from Users a
join Register b
on a.user_id = b.user_id
group by b.contest_id
order by percentage desc, b.contest_id;