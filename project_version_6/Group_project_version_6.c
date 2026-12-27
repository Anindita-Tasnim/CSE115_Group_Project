#include <stdio.h>
#include <string.h>
#define VAT_RATE 0.05
#define MAX 100
#define DISHES 10
#define DATA_FILE "order.txt"
// Dish structure
typedef struct {
    char code[4];
    char name[20];
    double grams;
    double cost_kg;
} Dish;
// One dish inside an order
typedef struct {
    Dish dish;
    double total_ingredient, cost;
} Item;
// Order structure (holds many dishes)
typedef struct {
    int id;
    Item items[DISHES];
    int count;              // number of dishes in this order
    int serving, guest;
    double scaling;
    double cost, discount, total_cost;
} Order;
// Predefined dish menu
const Dish menu[DISHES] = {
    {"101", "Chicken Biryani", 250, 450},
    {"102", "Beef Korma",      300, 500},
    {"103", "Vegetable Pulao", 200, 250},
    {"104", "Beef Tehari",     300, 600},
    {"105", "Bhuna Khichuri",  280, 300},
    {"106", "Chicken Roast",   400, 350},
    {"107", "Mutton Rezala",   300, 1100},
    {"108", "Fish Curry",      300, 450},
    {"109", "Firni",           150, 200},
    {"110", "Borhani",         250, 180}
};
// Global array
Order orders[MAX];
int n = 0;
// Function prototypes
void banner(void);
void show_menu(void);
void add_order(void);
Order add_dishes(Order o);
Order calc_scaling(Order o);
Order calc_total_cost(Order o);
Order apply_discount(Order o);
void print_invoice(Order o);
int find_by_id(int id, int low, int high);
void delete_order(void);
void show_summary(void);
void save_to_file(void);
void load_from_file(void);
int main(void)
{
    int choice;
    load_from_file();
    printf("========================================\n");
    printf("       CATERING ORDER MANAGEMENT\n");
    printf("========================================\n");
    do
    {
        banner();
        printf("\nEnter your choice: ");
        if(scanf("%d", &choice) != 1)
        {
            if(feof(stdin))  break;
            scanf("%*s");
            choice = 0;
        }
        switch(choice)
        {
            case 1:
                show_menu(); break;
            case 2:
                add_order();   break;
            case 3:
                if(n == 0)
                    printf("\nPlease add an order first!\n");
                else
                    orders[n - 1] = apply_discount(orders[n - 1]);  break;
            case 4:
                if(n == 0)
                    printf("\nPlease add an order first!\n");
                else
                    print_invoice(orders[n - 1]);  break;
            case 5:
                delete_order();   break;
            case 6:
                show_summary();   break;
            case 7:
                save_to_file();
                printf("\nData saved to %s\n", DATA_FILE);   break;
            case 8:
                save_to_file();
                printf("\nThank you for using our system!\n"); break;
            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    } while(choice != 8);
    return 0;
}
// Display main menu
void banner(void)
{
    printf("\n--------------- MAIN MENU --------------\n");
    printf("1. Show Food Menu\n");
    printf("2. Add Catering Order\n");
    printf("3. Apply Discount\n");
    printf("4. Print Invoice\n");
    printf("5. Delete Order\n");
    printf("6. List All Orders\n");
    printf("7. Save and Load\n");
    printf("8. Exit\n");
}
// Show food menu
void show_menu(void)
{
    int i;
    printf("\n");
    printf("=============================== FOOD MENU ===============================\n");
    printf("%-8s %-20s %-12s %-18s %-12s\n",
           "Code", "Name", "Serving", "Main Ingredient", "Cost/kg");
    printf("-------------------------------------------------------------------------\n");
    for(i = 0; i < DISHES; i++)
    {
        printf("%-8s %-20s %-12d %-18.0lf %-12.2lf\n",
               menu[i].code, menu[i].name, 8,
               menu[i].grams, menu[i].cost_kg);
    }
}
// Ask for dish codes until -1
Order add_dishes(Order o)
{
    int i, pos;
    char input[20];
    printf("Enter dish code(-1 to finish): ");
    while(o.count < DISHES)
    {
        if(scanf("%19s", input) != 1 || strcmp(input, "-1") == 0)   break;
        pos = -1;
        for(i = 0; i < DISHES; i++)
        {
            if(strcmp(menu[i].code, input) == 0)
                pos = i;
        }
        if(pos == -1)
        {
            printf("Invalid dish code!\n"); continue;
        }
        for(i = 0; i < o.count; i++)
        {
            if(strcmp(o.items[i].dish.code, input) == 0)   break;
        }
        if(i < o.count)
        {
            printf("This dish is already in the order!\n");  continue;
        }
        o.items[o.count].dish = menu[pos];
        o.count++;
        printf("Added: %s\n", menu[pos].name);
    }
    return o;
}
// Add one order with one or more dishes
void add_order(void)
{
    Order o = {0};
    if(n == MAX)
    {
        printf("\nStorage is full!\n");
        return;
    }
    o.id = (n == 0) ? 1001 : orders[n - 1].id + 1;
    o.serving = 8;
    o = add_dishes(o);
    if(o.count == 0)
    {
        printf("No dish selected. Order cancelled.\n");
        return;
    }
    o = calc_scaling(o);
    if(o.guest <= 0)
        return;
    orders[n] = calc_total_cost(o);
    n++;
    printf("Order ID: %d\n", o.id);
}
// Calculate scaling factor and ingredient for every dish
Order calc_scaling(Order o)
{
    int i;
    printf("\n=========== SCALING CALCULATION =========\n");
    do
    {
        printf("Enter number of guests: ");
        if(scanf("%d", &o.guest) != 1)
        {
            o.guest = 0;
            if(feof(stdin))
                return o;
            scanf("%*s");
        }
        if(o.guest <= 0)
            printf("Invalid! Guest number must be positive.\n");
    } while(o.guest <= 0);
    o.scaling = (double)o.guest / o.serving;
    printf("\nScaling Factor = %.2lf\n", o.scaling);
    for(i = 0; i < o.count; i++)
    {
        o.items[i].total_ingredient = o.scaling * o.items[i].dish.grams;
        printf("%-20s %.2lf grams\n",
               o.items[i].dish.name, o.items[i].total_ingredient);
    }
    printf("-----------------------------------------\n");
    return o;
}
// Calculate cost of each dish and the whole total
Order calc_total_cost(Order o)
{
    int i;
    double amount;
    o.cost = 0;
    for(i = 0; i < o.count; i++)
    {
        o.items[i].cost = (o.items[i].total_ingredient / 1000)
                          * o.items[i].dish.cost_kg;
        o.cost = o.cost + o.items[i].cost;
    }
    amount = o.cost - o.discount;
    o.total_cost = amount + amount * VAT_RATE;
    return o;
}
// Apply 10% discount on 5000 Tk or more
Order apply_discount(Order o)
{
    printf("\n================ DISCOUNT ===============\n");
    if(o.cost < 5000)
    {
        printf("No discount. Minimum is 5000 Tk.\n");
    }
    else
    {
        o.discount = o.cost * 0.10;
        o = calc_total_cost(o);
        printf("10%% discount applied: %.2lf\n", o.discount);
    }
    return o;
}
// Print invoice
void print_invoice(Order o)
{
    int i;
    printf("\nOrder confirmed!\n\n");
    printf("================ INVOICE ================\n");
    printf("Order ID           : %d\n", o.id);
    printf("Number of Guests   : %d\n", o.guest);
    printf("Scaling Factor     : %.2lf\n", o.scaling);
    printf("-----------------------------------------\n");
    printf("%-18s %10s %11s\n", "Dish", "Grams", "Cost");
    for(i = 0; i < o.count; i++)
    {
        printf("%-18s %10.2lf %11.2lf\n", o.items[i].dish.name,
               o.items[i].total_ingredient, o.items[i].cost);
    }
    printf("-----------------------------------------\n");
    printf("Ingredient Cost    : %.2lf\n", o.cost);
    printf("Discount           : %.2lf\n", o.discount);
    printf("VAT (5%%)           : %.2lf\n",
           o.total_cost - (o.cost - o.discount));
    printf("-----------------------------------------\n");
    printf("TOTAL COST         : %.2lf\n", o.total_cost);
    printf("=========================================\n");
}
// Recursive binary search (orders are sorted by ID)
int find_by_id(int id, int low, int high)
{
    int mid;
    if(low > high)
        return -1;
    mid = (low + high) / 2;
    if(orders[mid].id == id)
        return mid;
    if(id < orders[mid].id)
        return find_by_id(id, low, mid - 1);
    return find_by_id(id, mid + 1, high);
}
// Delete order
void delete_order(void)
{
    int i, id, pos;
    printf("\n============== DELETE ORDER =============\n");
    printf("Enter order ID: ");
    if(scanf("%d", &id) != 1)
    {
        scanf("%*s");
        id = 0;
    }
    pos = find_by_id(id, 0, n - 1);
    if(pos == -1)
    {
        printf("Order not found!\n");
        return;
    }
    for(i = pos; i < n - 1; i++)
        orders[i] = orders[i + 1];
    n--;
    printf("Order deleted successfully!\n");
    printf("-----------------------------------------\n");
}
// Show summary
void show_summary(void)
{
    int i, j;
    double grand_total = 0;
    printf("\n============== ORDER SUMMARY ============\n");
    printf("Total Records: %d\n", n);
    printf("-----------------------------------------\n");
    for(i = 0; i < n; i++)
    {
        printf("ID: %d | Guests: %d\nDishes: ",
               orders[i].id, orders[i].guest);
        for(j = 0; j < orders[i].count; j++)
        {
            printf("%s%s", j > 0 ? ", " : "", orders[i].items[j].dish.name);
        }
        printf("\nTotal Cost: %.2lf\n", orders[i].total_cost);
        grand_total = grand_total + orders[i].total_cost;
        printf("-----------------------------------------\n");
    }
    printf("Grand Total Cost: %.2lf\n", grand_total);
}
// Save data to a readable text file
void save_to_file(void)
{
    int i, j;
    FILE *fp = fopen(DATA_FILE, "w");
    if(fp == NULL)
    {
        printf("\nFile cannot be opened!\n");
        return;
    }
    for(i = 0; i < n; i++)
    {
        fprintf(fp, "Order %d | Guests %d | Discount %.2lf | Dishes %d\n",
                orders[i].id, orders[i].guest,
                orders[i].discount, orders[i].count);
        for(j = 0; j < orders[i].count; j++)
        {
            fprintf(fp, "%s | %s | %.2lf grams | %.2lf Tk\n",
                    orders[i].items[j].dish.code,
                    orders[i].items[j].dish.name,
                    orders[i].items[j].total_ingredient,
                    orders[i].items[j].cost);
        }
        fprintf(fp, "Total: %.2lf Tk\n\n", orders[i].total_cost);
    }
    fclose(fp);
}
// Load data back from the text file
void load_from_file(void)
{
    int i, j;
    char code[4];
    FILE *fp = fopen(DATA_FILE, "r");
    if(fp == NULL)
        return;
    n = 0;
    while(n < MAX)
    {
        Order o = {0};
        if(fscanf(fp, " Order %d | Guests %d | Discount %lf | Dishes %d",
                  &o.id, &o.guest, &o.discount, &o.count) != 4)
            break;
        if(o.count < 1 || o.count > DISHES)
            break;
        o.serving = 8;
        o.scaling = (double)o.guest / o.serving;
        for(i = 0; i < o.count; i++)
        {
            if(fscanf(fp, " %3s%*[^\n]", code) != 1)
                break;
            for(j = 0; j < DISHES; j++)
            {
                if(strcmp(menu[j].code, code) == 0)
                    o.items[i].dish = menu[j];
            }
            o.items[i].total_ingredient = o.scaling * o.items[i].dish.grams;
        }
        fscanf(fp, " Total:%*[^\n]");
        orders[n] = calc_total_cost(o);
        n++;
    }
    fclose(fp);
}
