#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Employee {
    int empId;
    char name[50];
    char department[30];
    float basic;
    float hra;
    float da;
    float pf;
    float tax;
    float net;
};
float calculateTax(float gross) {
    float tax = 0;
    if (gross <= 25000)
        tax = 0;
    else if (gross <= 50000)
        tax = 0.05 * (gross - 25000);
    else
        tax = (0.05 * 25000) + (0.10 * (gross - 50000));
    return tax;
}
void addEmployee() {
    FILE *fp = fopen("employee.txt", "a");
    struct Employee e;
    printf("Enter Employee ID: ");
    scanf("%d", &e.empId);
    printf("Enter Name: ");
    scanf(" %[^\n]", e.name);
 printf("Enter Department: ");
   scanf(" %[^\n]", e.department);
    printf("Enter Basic Salary: ");
    scanf("%f", &e.basic);
    e.hra = 0.20 * e.basic;
    e.da  = 0.10 * e.basic;
    e.pf  = 0.12 * e.basic;
    float gross = e.basic + e.hra + e.da;
    e.tax = calculateTax(gross);
    e.net = gross - e.pf - e.tax;
    fprintf(fp, "%d %s %s %.2f %.2f %.2f %.2f %.2f %.2f\n",e.empId, e.name, e.department,e.basic, e.hra, e.da, e.pf, e.tax, e.net);
    fclose(fp);
    printf("Employee added successfully!\n");
}
void displayAll() {
    FILE *fp = fopen("employee.txt", "r");
    struct Employee e;
 if (fp == NULL) {
        printf("No records found.\n");
        return;
    }
    printf("\nID  Name  Dept  Basic  Net\n");
    while (fscanf(fp, "%d %s %s %f %f %f %f %f %f",&e.empId, e.name, e.department,&e.basic, &e.hra, &e.da, &e.pf, &e.tax, &e.net) != EOF) {
     printf("%d %s %s %.2f %.2f\n", e.empId, e.name, e.department, e.basic, e.net);
    }
    fclose(fp);
}
void searchEmployee() {
    FILE *fp = fopen("employee.txt", "r");
    struct Employee e;
    int id, found = 0;
    printf("Enter Employee ID to search: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f %f %f %f %f",&e.empId, e.name, e.department,&e.basic, &e.hra, &e.da, &e.pf, &e.tax, &e.net) != EOF) {
        if (e.empId == id) {
            found = 1;
            printf("\nRecord Found:\n");
            printf("ID: %d\nName: %s\nDept: %s\n", e.empId, e.name, e.department);
            printf("Basic: %.2f\nHRA: %.2f\nDA: %.2f\nPF: %.2f\nTax: %.2f\nNet: %.2f\n",e.basic, e.hra, e.da, e.pf, e.tax, e.net);
            break;
        }
    }
    if (!found)
        printf("Employee not found.\n");
    fclose(fp);
}
void updateEmployee() {
    FILE *fp = fopen("employee.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Employee e;
    int id, found = 0;
    printf("Enter Employee ID to update: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f %f %f %f %f",e.empId, e.name, e.department,&e.basic, &e.hra, &e.da, &e.pf, &e.tax, &e.net) != EOF) {
        if (e.empId == id) {
            found = 1;
            printf("Enter New Name: ");
            scanf(" %[^\n]", e.name);
            printf("Enter New Department: ");
            scanf(" %[^\n]", e.department);
            printf("Enter New Basic Salary: ");
            scanf("%f", &e.basic);
            e.hra = 0.20 * e.basic;
            e.da  = 0.10 * e.basic;
            e.pf  = 0.12 * e.basic;
            float gross = e.basic + e.hra + e.da;
            e.tax = calculateTax(gross);
            e.net = gross - e.pf - e.tax;
        }
        fprintf(temp, "%d %s %s %.2f %.2f %.2f %.2f %.2f %.2f\n",e.empId, e.name, e.department,e.basic, e.hra, e.da, e.pf, e.tax, e.net);
    }
    fclose(fp);
    fclose(temp);
    remove("employee.txt");
    rename("temp.txt", "employee.txt");
    if (found)
        printf("Employee updated successfully!\n");
    else
        printf("Employee not found.\n");
}
void deleteEmployee() {
    FILE *fp = fopen("employee.txt", "r");
    FILE *temp = fopen("temp.txt", "w");
    struct Employee e;
    int id, found = 0;
    printf("Enter Employee ID to delete: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f %f %f %f%f",&e.empId, e.name, e.department, &e.basic, &e.hra, &e.da, &e.pf, &e.tax, &e.net) != EOF) {
        if (e.empId != id) {
            fprintf(temp, "%d %s %s %.2f %.2f %.2f %.2f %.2f %.2f\n",e.empId, e.name, e.department,e.basic, e.hra, e.da, e.pf, e.tax, e.net);
        } else {
            found = 1;
        }
    }
    fclose(fp);
    fclose(temp);
    remove("employee.txt");
    rename("temp.txt", "employee.txt");
    if (found)
        printf("Employee deleted successfully!\n");
    else
        printf("Employee not found.\n");
}
void generatePayslip() {
    FILE *fp = fopen("employee.txt", "r");
    struct Employee e;
    int id, found = 0;
    printf("Enter Employee ID for payslip: ");
    scanf("%d", &id);
    while (fscanf(fp, "%d %s %s %f %f %f %f %f %f",&e.empId, e.name, e.department,&e.basic, &e.hra, &e.da, &e.pf, &e.tax, &e.net) != EOF) {
        if (e.empId == id) {
            found = 1;
            printf("\n------ PAYSLIP ------\n");
            printf("Employee ID : %d\n", e.empId);
            printf("Name        : %s\n", e.name);
            printf("Department  : %s\n", e.department);
            printf("Basic       : %.2f\n", e.basic);
            printf("HRA         : %.2f\n", e.hra);
            printf("DA          : %.2f\n", e.da);
            printf("PF          : %.2f\n", e.pf);
            printf("Tax         : %.2f\n", e.tax);
            printf("Net Pay     : %.2f\n", e.net);
            break;
        }
    }
    if (!found)
        printf("Employee not found.\n");

    fclose(fp);
}
int main() {
    int choice;
    do {
        printf("\nEMPLOYEE PAYROLL SYSTEM\n");
        printf("1. Add Employee\n");
        printf("2. Display All\n");
        printf("3. Search Employee\n");
        printf("4. Update Employee\n");
        printf("5. Delete Employee\n");
        printf("6. Generate Payslip\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1: addEmployee(); break;
            case 2: displayAll(); break;
            case 3: searchEmployee(); break;
            case 4: updateEmployee(); break;
            case 5: deleteEmployee(); break;
            case 6: generatePayslip(); break;
            case 0: printf("Exiting the program...\n"); break;
            default: printf("Invalid choice!\n");
        }
    } while (choice != 0);
    return 0;
}

