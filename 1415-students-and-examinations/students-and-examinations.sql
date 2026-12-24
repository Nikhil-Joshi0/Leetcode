select a.student_id, a.student_name, b.subject_name, count(c.subject_name) as attended_exams
from Students a
cross  join Subjects b
left join Examinations c
on
a.student_id = c.student_id and
b.subject_name = c.subject_name
group by a.student_id, a.student_name, b.subject_name#count combination of id, name and subject.
order by a.student_id, a.student_name;#ascending order of id and subjects name