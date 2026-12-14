#include <stdio.h>
#include <string.h>
#define VAT_RATE 0.05
#define MAX 100
// Predefined dish menu
char dish_code[3][4] = {"101", "102", "103"};
char dish_name[3][20] = {
    "Chicken Biryani",
    "Beef Korma",
    "Vegetable Pulao"
};
double dish_grams[3] = {250, 300, 200};
double dish_cost_kg[3] = {450, 500, 250};
// Global arrays
int id[MAX];
char name[MAX][31];
int serving[MAX], guest[MAX];
double ingredient[MAX];
double cost_per_kg[MAX];
double total_cost[MAX];
int n = 0;
// Function prototypes
void banner(void);
int add_dish(void);
double calc_scaling(int record);
double calc_total_cost(int record, double s);
void show_summary(void);
void save_to_file(void);
void load_from_file(void);
int main(void)
{
    int choice, record = -1;
    double s = 0;
    load_from_file();
    do
    {
        banner();
        printf("\nEnter your choice: ");
        scanf("%d", &choice);
        switch(choice)
        {
            case 1:
                record = add_dish();
                s = 0;
                break;
            case 2:
                if(record == -1)
                {
                    printf("\nPlease select a dish first!\n");
                }
                else
                {
                    s = calc_scaling(record);
                }
                break;
            case 3:
                if(record == -1 || s == 0)
                {
                    printf("\nPlease complete options 1 and 2 first!\n");
                }
                else
                {
                    total_cost[record] = calc_total_cost(record, s);
                }
                break;
            case 4:
                show_summary();
                break;
            case 5:
                save_to_file();
                printf("\nThank you for using our system!\n");
                break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 5);
    return 0;
}
// Display main menu
void banner(void)
{
    printf("\n");
    printf("========================================\n");
    printf("       CATERING ORDER MANAGEMENT\n");
    printf("========================================\n");
    printf("\n--------------- MAIN MENU --------------\n");
    printf("1. Add Catering Order\n");
    printf("2. Calculate Scaling Factor\n");
    printf("3. Calculate Total Cost\n");
    printf("4. Show Summary\n");
    printf("5. Exit\n");
    printf("----------------------------------------\n");
}
// Add dish
int add_dish(void)
{
    int i, pos = -1;
    char input[20];
    if(n == MAX)
    {
        printf("\nStorage is full!\n");
        return -1;
    }
    printf("\n");
    printf("================================ FOOD MENU ================================================\n");
    printf("%-8s %-20s %-12s %-18s %-12s %-10s\n",
           "Code", "Name", "Serving", "Main Ingredient", "Cost/kg", "Guests");
    printf("------------------------------------------------------------------------------------------\n");
    printf("%-8s %-20s %-12d %-18s %-12.2lf %-10d\n",
           dish_code[0], dish_name[0], 8, "250 g", 450.00, 140);
    printf("%-8s %-20s %-12d %-18s %-12.2lf %-10d\n",
           dish_code[1], dish_name[1], 8, "300 g", 500.00, 140);
    printf("%-8s %-20s %-12d %-18s %-12.2lf %-10d\n",
           dish_code[2], dish_name[2], 8, "200 g", 250.00, 140);
    printf("------------------------------------------------------------------------------------------\n");
    printf("\nEnter dish code: ");
    scanf("%19s", input);
    for(i = 0; i < 3; i++)
    {
        if(strcmp(dish_code[i], input) == 0)
        {
            pos = i;
            break;
        }
    }
    if(pos == -1)
    {
        printf("\nInvalid dish code!\n");
        return -1;
    }
    id[n] = pos + 101;
    strcpy(name[n], dish_name[pos]);
    serving[n] = 8;
    guest[n] = 0;
    ingredient[n] = dish_grams[pos];
    cost_per_kg[n] = dish_cost_kg[pos];
    total_cost[n] = 0;
    printf("\n-----------------------------------------\n");
    printf("Dish selected successfully!\n");
    printf("Selected Dish: %s\n", name[n]);
    printf("-----------------------------------------\n");
    n++;
    return n - 1;
}
// Calculate scaling factor
double calc_scaling(int record)
{
    double scaling;
    printf("\n");
    printf("=========== SCALING CALCULATION =========\n");
    do
    {
        printf("Enter number of guests: ");
        scanf("%d", &guest[record]);
        if(guest[record] <= 0)
        {
            printf("Invalid! Guest number must be positive.\n");
        }
    } while(guest[record] <= 0);
    scaling = (double)guest[record] / serving[record];
    printf("\nScaling Factor = %.2lf\n", scaling);
    printf("-----------------------------------------\n");
    return scaling;
}
// Calculate total cost
double calc_total_cost(int record, double s)
{
    double total_ingredient;
    double cost, vat, total;
    total_ingredient = s * ingredient[record];
    cost = (total_ingredient / 1000) * cost_per_kg[record];
    vat = cost * VAT_RATE;
    total = cost + vat;
    printf("\n");
    printf("============= COST SUMMARY ==============\n");
    printf("Dish Name          : %s\n", name[record]);
    printf("Number of Guests   : %d\n", guest[record]);
    printf("Scaling Factor     : %.2lf\n", s);
    printf("Total Ingredient   : %.2lf grams\n", total_ingredient);
    printf("-----------------------------------------\n");
    printf("Ingredient Cost    : %.2lf\n", cost);
    printf("VAT (5%%)           : %.2lf\n", vat);
    printf("-----------------------------------------\n");
    printf("TOTAL COST         : %.2lf\n", total);
    printf("=========================================\n");
    return total;
}
// Show summary
void show_summary(void)
{
    int i;
    double grand_total = 0;
    printf("\n");
    printf("============== ORDER SUMMARY ============\n");
    printf("Total Records: %d\n", n);
    printf("-----------------------------------------\n");
    for(i = 0; i < n; i++)
    {
        printf("ID: %d | Dish: %s | Guests: %d\n",
               id[i], name[i], guest[i]);
        printf("Total Cost: %.2lf\n", total_cost[i]);
        grand_total = grand_total + total_cost[i];
        printf("-----------------------------------------\n");
    }
    printf("Grand Total Cost: %.2lf\n", grand_total);
    printf("=========================================\n");
}
// Save data to file
void save_to_file(void)
{
    FILE *fp;
    int i;
    fp = fopen("orders.txt", "w");
    if(fp == NULL)
    {
        printf("\nFile cannot be opened!\n");
        return;
    }
    for(i = 0; i < n; i++)
    {
        fprintf(fp, "%d|%s|%d|%d|%.2lf|%.2lf|%.2lf\n",
                id[i], name[i], serving[i], guest[i],
                ingredient[i], cost_per_kg[i], total_cost[i]);
    }
    fclose(fp);
    printf("\nData saved successfully!\n");
}
// Load data from file
void load_from_file(void)
{
    FILE *fp;
    fp = fopen("orders.txt", "r");
    if(fp == NULL)
    {
        return;
    }
    n = 0;
    while(n < MAX &&
          fscanf(fp, "%d|%30[^|]|%d|%d|%lf|%lf|%lf",
                 &id[n], name[n], &serving[n], &guest[n],
                 &ingredient[n], &cost_per_kg[n],
                 &total_cost[n]) == 7)
    {
        n++;
    }
    fclose(fp);
}
