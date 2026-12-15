# Write your MySQL query statement below

select emp.name as Employee from Employee emp join Employee m on emp.managerId=m.id where emp.salary>m.salary; 