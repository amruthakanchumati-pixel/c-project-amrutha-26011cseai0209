
#include <stdio.h>
#include <string.h>

#define MAX 100

struct Product {
    int sku;
    char name[50];
    int quantity;
    float price;
};

void addProduct(struct Product *p, int *n) {
    printf("Enter SKU: ");
    scanf("%d", &p[*n].sku);

    printf("Enter product name: ");
    scanf(" %49[^\n]", p[*n].name);

    printf("Enter quantity: ");
    scanf("%d", &p[*n].quantity);

    printf("Enter unit price: ");
    scanf("%f", &p[*n].price);

    if (p[*n].quantity < 0 || p[*n].price < 0) {
        printf("Invalid quantity or price!\n");
        return;
    }

    (*n)++;
    printf("Product added successfully!\n");
}

void displayProducts(struct Product *p, int n) {
    int i;

    printf("\n--- INVENTORY DETAILS ---\n");

    for (i = 0; i < n; i++) {
        printf("\nSKU: %d", p[i].sku);
        printf("\nName: %s", p[i].name);
        printf("\nQuantity: %d", p[i].quantity);
        printf("\nPrice: %.2f\n", p[i].price);
    }
}

void sellProduct(struct Product *p, int n) {
    int sku, qty, i;

    printf("Enter SKU: ");
    scanf("%d", &sku);

    for (i = 0; i < n; i++) {
        if (p[i].sku == sku) {
            printf("Enter quantity to sell: ");
            scanf("%d", &qty);

            if (qty > 0 && qty <= p[i].quantity) {
                p[i].quantity -= qty;
                printf("Sale successful!\n");
            } else {
                printf("Invalid quantity or insufficient stock!\n");
            }
            return;
        }
    }

    printf("Product not found!\n");
}

void restockProduct(struct Product *p, int n) {
    int sku, qty, i;

    printf("Enter SKU: ");
    scanf("%d", &sku);

    for (i = 0; i < n; i++) {
        if (p[i].sku == sku) {
            printf("Enter quantity to add: ");
            scanf("%d", &qty);

            if (qty > 0 && p[i].quantity <= 2147483647 - qty) {
                p[i].quantity += qty;
                printf("Stock updated successfully!\n");
            } else {
                printf("Invalid quantity!\n");
            }
            return;
        }
    }

    printf("Product not found!\n");
}

void totalValue(struct Product *p, int n) {
    int i;
    double total = 0;

    for (i = 0; i < n; i++) {
        total += p[i].quantity * p[i].price;
    }

    printf("Total inventory value: %.2f\n", total);
}

void loadFile(struct Product *p, int *n) {
    FILE *fp = fopen("inventory.txt", "r");

    if (fp == NULL)
        return;

    while (*n < MAX &&
           fscanf(fp, "%d %49[^\n]\n%d %f",
                  &p[*n].sku,
                  p[*n].name,
                  &p[*n].quantity,
                  &p[*n].price) == 4) {
        (*n)++;
    }

    fclose(fp);
}

void saveFile(struct Product *p, int n) {
    int i;
    FILE *fp = fopen("inventory.txt", "w");

    if (fp == NULL) {
        printf("File saving failed!\n");
        return;
    }

    for (i = 0; i < n; i++) {
        fprintf(fp, "%d %s\n%d %.2f\n",
                p[i].sku,
                p[i].name,
                p[i].quantity,
                p[i].price);
    }

    fclose(fp);
    printf("Inventory saved successfully!\n");
}

int main() {
    struct Product products[MAX];
    int n = 0, choice;

    loadFile(products, &n);

    do {
        printf("\n===== INVENTORY STOCK LEDGER =====\n");
        printf("1. Add Product\n");
        printf("2. Display Products\n");
        printf("3. Sell Product\n");
        printf("4. Restock Product\n");
        printf("5. Total Inventory Value\n");
        printf("6. Save and Exit\n");

        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        switch (choice) {
            case 1:
                if (n < MAX)
                    addProduct(products, &n);
                else
                    printf("Inventory is full!\n");
                break;

            case 2:
                displayProducts(products, n);
                break;

            case 3:
                sellProduct(products, n);
                break;

            case 4:
                restockProduct(products, n);
                break;

            case 5:
                totalValue(products, n);
                break;

            case 6:
                saveFile(products, n);
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 6);

    return 0;
}
