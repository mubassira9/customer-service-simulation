#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_LEN 64

typedef struct {
    int ID;         // Employee ID
    int time;       // When the employee will be free
    int count;      // How many customers served
} Employee;

typedef struct Customer Customer;

struct Customer {
    char ID[MAX_ID_LEN];
    int serviceCode;     // 1 for Teller, 2 for Customer Service
    int arrivalTime;
    int serviceTime;
    Employee *servedBy;
    Customer *next;
};

// Function Prototypes
void initEmployee(Employee *e, int id);
Customer* inputCustomer(void);
void serveCustomer(Customer *cust, Employee *emp);
void assignToCS(Customer *cust, Employee *cs1, Employee *cs2);
void addCustomerSorted(Customer **head, Customer *newCust);
void freeCustomerList(Customer *head);
void printCustomerInfo(const Customer *head);

int main() {
    int queueLength;
    Customer *customerList = NULL;

    Employee *cs1 = malloc(sizeof(Employee));
    Employee *cs2 = malloc(sizeof(Employee));
    if (!cs1 || !cs2) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    initEmployee(cs1, 1);
    initEmployee(cs2, 2);

    printf("Enter number of customers in queue: ");
    scanf("%d", &queueLength);

    for (int i = 0; i < queueLength; i++) {
        printf("\n--- Input Customer %d ---\n", i + 1);
        Customer *newCust = inputCustomer();
        addCustomerSorted(&customerList, newCust);
    }

    for (Customer *cust = customerList; cust != NULL; cust = cust->next) {
        if (cust->serviceCode == 2) {
            assignToCS(cust, cs1, cs2);
        } else {
            // Placeholder if teller logic is added in future
            printf("Customer %s requested teller, but only CS available.\n", cust->ID);
        }
    }

    printf("\n--- Service Summary ---\n");
    printf("CS1 served %d customer(s).\n", cs1->count);
    printf("CS2 served %d customer(s).\n", cs2->count);

    printCustomerInfo(customerList);

    // Clean up
    freeCustomerList(customerList);
    free(cs1);
    free(cs2);

    return 0;
}

// Initializes an employee with default values
void initEmployee(Employee *e, int id) {
    e->ID = id;
    e->time = 0;
    e->count = 0;
}

// Allocates and fills a Customer struct from user input
Customer* inputCustomer() {
    Customer *cust = malloc(sizeof(Customer));
    if (!cust) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    printf("Customer ID: ");
    scanf("%63s", cust->ID);

    printf("Service Type (1 = Teller, 2 = Customer Service): ");
    scanf("%d", &cust->serviceCode);

    printf("Arrival Time: ");
    scanf("%d", &cust->arrivalTime);

    printf("Service Time Needed: ");
    scanf("%d", &cust->serviceTime);

    cust->servedBy = NULL;
    cust->next = NULL;

    return cust;
}

// Assigns a customer to the CS with the earliest available time
void assignToCS(Customer *cust, Employee *cs1, Employee *cs2) {
    if (cs1->time <= cs2->time) {
        serveCustomer(cust, cs1);
    } else {
        serveCustomer(cust, cs2);
    }
}

// Updates employee and customer info after service
void serveCustomer(Customer *cust, Employee *emp) {
    cust->servedBy = emp;
    emp->count++;

    if (cust->arrivalTime > emp->time) {
        emp->time = cust->arrivalTime + cust->serviceTime;
    } else {
        emp->time += cust->serviceTime;
    }
}

// Inserts customer into list sorted by arrivalTime
void addCustomerSorted(Customer **head, Customer *newCust) {
    if (!(*head) || newCust->arrivalTime < (*head)->arrivalTime) {
        newCust->next = *head;
        *head = newCust;
        return;
    }

    Customer *current = *head;
    while (current->next && current->next->arrivalTime < newCust->arrivalTime) {
        current = current->next;
    }

    newCust->next = current->next;
    current->next = newCust;
}

// Frees all dynamically allocated customers
void freeCustomerList(Customer *head) {
    Customer *tmp;
    while (head) {
        tmp = head;
        head = head->next;
        free(tmp);
    }
}

// Optional: Print which employee served each customer
void printCustomerInfo(const Customer *head) {
    printf("\n--- Customer Service Report ---\n");
    for (const Customer *cust = head; cust != NULL; cust = cust->next) {
        if (cust->servedBy) {
            printf("Customer %s was served by Employee CS%d\n", cust->ID, cust->servedBy->ID);
        } else {
            printf("Customer %s was not served.\n", cust->ID);
        }
    }
}

