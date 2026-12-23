# Inventory Stock Ledger with File Update

## What the Project Does
This is a console-based **Inventory Stock Ledger** written in C using an array of `struct Product`. Each product stores:
- **SKU** (integer code)
- **Product Name**
- **Quantity**
- **Unit Price**

### Features
- Loads existing stock records from `inventory.txt` at startup if the file exists.
- Adds new products with validation for negative quantity or price.
- Displays all products in the inventory.
- Processes **sales** (reduces stock) and **restocks** (adds stock) using functions accepting `struct Product *`.
- Computes the **total inventory value**.
- Saves updated records back to `inventory.txt` when exiting.

## How to Compile and Run
1. Open a terminal in the project directory (or use **GitHub Codespaces**).
2. Compile the program:
   ```bash
   gcc inventory.c -o inventory
   ```
3. Run the program:
   ```bash
   ./inventory
   ```
   *(On Windows, run `inventory.exe`)*

## Sample Input and Output
```text
===== INVENTORY STOCK LEDGER =====
1. Add Product
2. Display Products
3. Sell Product
4. Restock Product
5. Total Inventory Value
6. Save and Exit
Enter your choice: 1
Enter SKU: 101
Enter product name: Wireless Mouse
Enter quantity: 20
Enter unit price: 450
Product added successfully!

Enter your choice: 3
Enter SKU: 101
Enter quantity to sell: 5
Sale successful!

Enter your choice: 5
Total inventory value: 6750.00

Enter your choice: 6
Inventory saved successfully!
Exiting program...
```
