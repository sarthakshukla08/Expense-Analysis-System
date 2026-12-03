
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store expense details
typedef struct {
    char date[20];
    char category[30];
    float amount;
} Expense;

// Function to calculate total expenses
float calculateTotal(Expense *expenses, int count)
{
    float total = 0;

    for (int i = 0; i < count; i++)
    {
        total = total + expenses[i].amount;
    }

    return total;
}

// Function to display all expenses
void viewExpenses(Expense *expenses, int count)
{
    if (count == 0)
    {
        printf("\nNo expenses recorded.\n");
        return;
    }

    printf("\n--- EXPENSE RECORDS ---\n");
    printf("%-15s %-15s %s\n", "Date", "Category", "Amount");

    for (int i = 0; i < count; i++)
    {
        printf("%-15s %-15s Rs. %.2f\n",
               expenses[i].date,
               expenses[i].category,
               expenses[i].amount);
    }
}

// Function to analyse category-wise expenses
void categoryAnalysis(Expense *expenses, int count)
{
    char categories[5][30] = {
        "Food", "Travel", "Shopping", "Education", "Other"
    };

    float total;

    printf("\n--- CATEGORY-WISE ANALYSIS ---\n");

    for (int i = 0; i < 5; i++)
    {
        total = 0;

        for (int j = 0; j < count; j++)
        {
            if (strcmp(expenses[j].category, categories[i]) == 0)
            {
                total = total + expenses[j].amount;
            }
        }

        printf("%s: Rs. %.2f\n", categories[i], total);
    }
}

// Function to check remaining budget
void checkBudget(Expense *expenses, int count, float budget)
{
    float total = calculateTotal(expenses, count);

    printf("\n--- BUDGET SUMMARY ---\n");
    printf("Monthly Budget: Rs. %.2f\n", budget);
    printf("Total Expenses: Rs. %.2f\n", total);

    if (total <= budget)
    {
        printf("Remaining Budget: Rs. %.2f\n", budget - total);
    }
    else
    {
        printf("Budget Exceeded by: Rs. %.2f\n", total - budget);
    }
}

// Function to save expenses in a file
void saveExpenses(Expense *expenses, int count)
{
    FILE *fp;

    fp = fopen("expenses.txt", "w");

    if (fp == NULL)
    {
        printf("Unable to save expenses.\n");
        return;
    }

    for (int i = 0; i < count; i++)
    {
        fprintf(fp, "%s %s %.2f\n",
                expenses[i].date,
                expenses[i].category,
                expenses[i].amount);
    }

    fclose(fp);

    printf("Expenses saved successfully.\n");
}

// Function to load previous expense records
void loadExpenses(Expense **expenses, int *count)
{
    FILE *fp;
    Expense temp;
    Expense *ptr;

    fp = fopen("expenses.txt", "r");

    if (fp == NULL)
    {
        return;
    }

    while (fscanf(fp, "%19s %29s %f",
                  temp.date,
                  temp.category,
                  &temp.amount) == 3)
    {
        ptr = realloc(*expenses,
                      (*count + 1) * sizeof(Expense));

        if (ptr == NULL)
        {
            printf("Memory allocation failed.\n");
            break;
        }

        *expenses = ptr;
        (*expenses)[*count] = temp;
        (*count)++;
    }

    fclose(fp);
}

// Function to clear incorrect input
void clearInput(void)
{
    int ch;

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

// Main function
int main()
{
    Expense *expenses = NULL;
    Expense *ptr;
    Expense temp;

    int count = 0;
    int choice, categoryChoice;
    float budget;

    char categories[5][30] = {
        "Food", "Travel", "Shopping", "Education", "Other"
    };

    // Load previously saved expenses
    loadExpenses(&expenses, &count);

    printf("========================================\n");
    printf("   PERSONAL EXPENSE MANAGEMENT SYSTEM\n");
    printf("========================================\n");

    printf("Enter your monthly budget: Rs. ");

    if (scanf("%f", &budget) != 1 || budget < 0)
    {
        printf("Invalid budget.\n");
        free(expenses);
        return 1;
    }

    do
    {
        printf("\n========== MAIN MENU ==========\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Calculate Total Expenses\n");
        printf("4. Category-wise Analysis\n");
        printf("5. Check Budget\n");
        printf("6. Save Expenses\n");
        printf("7. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Enter a number.\n");
            clearInput();
            choice = 0;
            continue;
        }

        switch (choice)
        {
            case 1:

                printf("Enter date (DD-MM-YYYY): ");
                scanf("%19s", temp.date);

                printf("\nSelect Category:\n");
                printf("1. Food\n");
                printf("2. Travel\n");
                printf("3. Shopping\n");
                printf("4. Education\n");
                printf("5. Other\n");

                printf("Enter category choice: ");

                if (scanf("%d", &categoryChoice) != 1)
                {
                    clearInput();
                    printf("Invalid category.\n");
                    break;
                }

                if (categoryChoice < 1 || categoryChoice > 5)
                {
                    printf("Invalid category.\n");
                    break;
                }

                strcpy(temp.category,
                       categories[categoryChoice - 1]);

                printf("Enter expense amount: Rs. ");

                if (scanf("%f", &temp.amount) != 1)
                {
                    clearInput();
                    printf("Invalid amount.\n");
                    break;
                }

                if (temp.amount <= 0)
                {
                    printf("Amount must be greater than zero.\n");
                    break;
                }

                // Increase memory for a new expense
                ptr = realloc(expenses,
                              (count + 1) * sizeof(Expense));

                if (ptr == NULL)
                {
                    printf("Memory allocation failed.\n");
                    break;
                }

                expenses = ptr;
                expenses[count] = temp;
                count++;

                printf("Expense added successfully!\n");

                saveExpenses(expenses, count);

                break;

            case 2:

                viewExpenses(expenses, count);
                break;

            case 3:

                printf("Total Expenses: Rs. %.2f\n",
                       calculateTotal(expenses, count));
                break;

            case 4:

                categoryAnalysis(expenses, count);
                break;

            case 5:

                checkBudget(expenses, count, budget);
                break;

            case 6:

                saveExpenses(expenses, count);
                break;

            case 7:

                saveExpenses(expenses, count);
                printf("Thank you for using the system!\n");
                break;

            default:

                printf("Invalid choice. Try again.\n");
        }

    } while (choice != 7);

    // Release dynamically allocated memory
    free(expenses);

    return 0;
}