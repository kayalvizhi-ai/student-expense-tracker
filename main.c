
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define FILE_NAME "expenses.txt"

typedef struct {
    char date[15];
    char category[20];
    char description[50];
    float amount;
} Expense;

Expense expenses[MAX];
int count = 0;
float monthlyBudget = 0.0f;

// Load previously saved expenses
void loadExpenses(void) {
    FILE *fp = fopen(FILE_NAME, "r");

    if (fp == NULL)
        return;

    while (count < MAX &&
           fscanf(fp, "%14[^,],%19[^,],%49[^,],%f\n",
                  expenses[count].date,
                  expenses[count].category,
                  expenses[count].description,
                  &expenses[count].amount) == 4) {
        count++;
    }

    fclose(fp);
}

// Add a new expense
void addExpense(void) {
    Expense e;
    int cat;

    if (count >= MAX) {
        printf("Expense list is full.\n");
        return;
    }

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%14s", e.date);

    printf("Category: 1.Food 2.Travel 3.Stationery 4.Other: ");

    if (scanf("%d", &cat) != 1 || cat < 1 || cat > 4) {
        printf("Invalid category.\n");
        while (getchar() != '\n');
        return;
    }

    const char *names[] = {
        "Food", "Travel", "Stationery", "Other"
    };

    strcpy(e.category, names[cat - 1]);

    printf("Enter one-word description (no spaces): ");
    scanf("%49s", e.description);

    printf("Enter amount: ");

    if (scanf("%f", &e.amount) != 1 || e.amount <= 0) {
        printf("Invalid amount. Must be greater than zero.\n");
        while (getchar() != '\n');
        return;
    }

    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Unable to open file.\n");
        return;
    }

    fprintf(fp, "%s,%s,%s,%.2f\n",
            e.date, e.category,
            e.description, e.amount);

    fclose(fp);

    expenses[count++] = e;

    printf("Expense added successfully.\n");
}

// Display all expenses
void viewExpenses(void) {
    int i;

    if (count == 0) {
        printf("No expenses recorded.\n");
        return;
    }

    printf("\nDATE         CATEGORY     DESCRIPTION     AMOUNT\n");

    for (i = 0; i < count; i++) {
        printf("%-12s %-14s %-17s %.2f\n",
               expenses[i].date,
               expenses[i].category,
               expenses[i].description,
               expenses[i].amount);
    }
}

// Calculate expense summary
void showSummary(void) {
    int i;

    float total = 0, food = 0, travel = 0;
    float stationery = 0, other = 0;

    for (i = 0; i < count; i++) {
        total += expenses[i].amount;

        if (strcmp(expenses[i].category, "Food") == 0)
            food += expenses[i].amount;

        else if (strcmp(expenses[i].category, "Travel") == 0)
            travel += expenses[i].amount;

        else if (strcmp(expenses[i].category, "Stationery") == 0)
            stationery += expenses[i].amount;

        else
            other += expenses[i].amount;
    }

    printf("\nTotal spent: Rs. %.2f\n", total);

    printf("Food: Rs. %.2f | Travel: Rs. %.2f\n",
           food, travel);

    printf("Stationery: Rs. %.2f | Other: Rs. %.2f\n",
           stationery, other);

    if (monthlyBudget > 0) {
        printf("Monthly budget: Rs. %.2f\n", monthlyBudget);

        if (total <= monthlyBudget)
            printf("Remaining: Rs. %.2f\n",
                   monthlyBudget - total);

        else
            printf("Budget exceeded by: Rs. %.2f\n",
                   total - monthlyBudget);
    }
}

// Set monthly budget
void setBudget(void) {
    printf("Enter monthly budget: ");

    if (scanf("%f", &monthlyBudget) != 1 ||
        monthlyBudget <= 0) {

        printf("Invalid budget.\n");
        monthlyBudget = 0;

        while (getchar() != '\n');
    }
    else {
        printf("Budget saved for this session.\n");
    }
}

// Main function
int main(void) {
    int choice;

    loadExpenses();

    do {
        printf("\n===== STUDENT EXPENSE TRACKER =====\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Expense Summary\n");
        printf("4. Set Monthly Budget\n");
        printf("5. Exit\n");

        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a number from 1 to 5.\n");

            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1:
                addExpense();
                break;

            case 2:
                viewExpenses();
                break;

            case 3:
                showSummary();
                break;

            case 4:
                setBudget();
                break;

            case 5:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid menu choice.\n");
        }

    } while (choice != 5);

    return 0;
}
