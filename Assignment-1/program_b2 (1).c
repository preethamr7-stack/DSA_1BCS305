#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char name[13];
    int emp_id;
    enum { FULL_TIME, CONTRACT } type;
    union {
        float salary;
        struct {
            float hourly_rate;
            int hours_worked;
        } contract_info;
    } pay;
} Employee;

int main() {
    int n, i, t;
    Employee *emp;
    float total_bill = 0.0f;

    printf("Enter number of employees: ");
    scanf("%d", &n);

    // a. Dynamically allocate array of n Employee structures
    emp = (Employee *)malloc(n * sizeof(Employee));
    if (emp == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // b. Read each employee and their respective union fields based on type
    for (i = 0; i < n; i++) {
        printf("\nEmployee %d:\n", i + 1);
        printf("Enter Employee ID and Name: ");
        scanf("%d %19s", &emp[i].emp_id, emp[i].name);
        printf("Enter Type (0 for FULL_TIME, 1 for CONTRACT): ");
        scanf("%d", &t);

        if (t == 0) {
            emp[i].type = FULL_TIME;
            printf("Enter Monthly Salary: ");
            scanf("%f", &emp[i].pay.salary);
        } else {
            emp[i].type = CONTRACT;
            printf("Enter Hourly Rate and Hours Worked: ");
            scanf("%f %d", &emp[i].pay.contract_info.hourly_rate,
                  &emp[i].pay.contract_info.hours_worked);
        }
    }

    // c & d. Print payslip for each employee and total salary bill
    printf("\n--- PAYSLIPS ---\n");
    for (i = 0; i < n; i++) {
        float total_pay = 0.0f;
        printf("ID: %d | Name: %-15s | ", emp[i].emp_id, emp[i].name);
        if (emp[i].type == FULL_TIME) {
            total_pay = emp[i].pay.salary;
            printf("Type: FULL_TIME | Total Pay: %.2f\n", total_pay);
        } else {
            total_pay = emp[i].pay.contract_info.hourly_rate *
                        emp[i].pay.contract_info.hours_worked;
            printf("Type: CONTRACT  | Total Pay: %.2f (%.2f x %d hrs)\n",
                   total_pay, emp[i].pay.contract_info.hourly_rate,
                   emp[i].pay.contract_info.hours_worked);
        }
        total_bill += total_pay;
    }

    printf("\nTotal Salary Bill of the Company: %.2f\n", total_bill);

    free(emp);
    emp = NULL;

    return 0;
}
