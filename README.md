# customer-service-simulation
C-based simulation of customer service operations with queue management and employee assignment.

# Features
- Dynamic input for multiple customers.  
- Supports two Customer Service employees (`CS1` and `CS2`).  
- Customers are served in order of **arrival time**.  
- Employees keep track of:
  - Total number of customers served.  
  - Their availability time after each service.  
- Generates a service report showing which employee served which customer.  

# Technologies Used
Language: C (Standard C11 compatible).  
Data Structures: Linked List for managing customer queue.  
Memory Management: Dynamic allocation with proper cleanup.  

# Example Run
Enter number of customers in queue: 3

--- Input Customer 1 ---
Customer ID: C101
Service Type (1 = Teller, 2 = Customer Service): 2
Arrival Time: 1
Service Time Needed: 5

--- Input Customer 2 ---
Customer ID: C102
Service Type (1 = Teller, 2 = Customer Service): 2
Arrival Time: 2
Service Time Needed: 3

--- Input Customer 3 ---
Customer ID: C103
Service Type (1 = Teller, 2 = Customer Service): 1
Arrival Time: 3
Service Time Needed: 4

Customer C103 requested teller, but only CS available.

--- Service Summary ---
CS1 served 1 customer(s).
CS2 served 1 customer(s).

--- Customer Service Report ---
Customer C101 was served by Employee CS1
Customer C102 was served by Employee CS2
Customer C103 was not served.

# Future Enhancements

- Add Teller support for service type 1.
- Implement priority queue for VIP customers.
- Export service summary to a CSV file for reporting.
