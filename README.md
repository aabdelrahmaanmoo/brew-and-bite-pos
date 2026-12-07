# Brew & Bite POS

A console point-of-sale system for a small café, written in C++17. It handles the menu and stock, orders with discounts and taxes, three payment methods, a customer loyalty program, and daily and weekly sales reports.

Built as the final C++ project of the Software Engineering Foundations diploma at Simulation Academy.

## Features

- **Menu & stock:** view, add items, restock, and change prices. A price change of more than 30% asks for confirmation. Items at 5 or fewer units are flagged `LOW`.
- **Orders:** dine-in, takeaway, or delivery. Up to 10 different items per order, up to 20 units each. Stock is checked before an item is added to the cart.
- **Drink sizes:** S / M / L at ×1.00 / ×1.25 / ×1.50 of the base price.
- **Discounts:** a 10 EGP combo for each drink + dessert pair, then the single best of:
  - Loyalty tier: Silver 5%, Gold 10%
  - Student card: 15%
  - Happy hour (15:00–17:59): 20% off drinks
- **Fees & taxes:** 12% service (dine-in only), 14% VAT, 25 EGP delivery fee (delivery needs a 100 EGP minimum subtotal), 1% card fee.
- **Payments:** cash (with change), card, or wallet (double loyalty points).
- **Loyalty:** 1 point per 10 EGP paid. Silver at 200 points, Gold at 500. Tier upgrades are announced at checkout.
- **Receipts:** numbered from 1001 with a check digit (digit sum mod 10), e.g. `#1001-2`.
- **Close day:** orders by type, revenue by payment method, average order, cash drawer reconciliation (over / short / balanced), best seller, and reorder list.
- **Weekly report:** units sold per day, weakest day, best seller, and top 3 items.

## Build & Run

Developer PowerShell for Visual Studio:

```powershell
cl /EHsc /std:c++17 main.cpp
.\main.exe
```

g++:

```bash
g++ -std=c++17 -Wall -o pos main.cpp
./pos
```

## Sample Run

A dine-in order for a Silver member during happy hour, paid in cash:

```text
Subtotal:         223.75
Combo x2:     -    20.00
Discount:     -    18.75  (happy hour 20% drinks)
Service 12%:       22.20
VAT 14%:           29.01
Delivery fee:       0.00
TOTAL:            236.21

------ RECEIPT #1001-2 ------
Sat | Dine in | Cash
Latte (M)          x2        93.75
Cheesecake         x2       130.00
Paid: 236.21 | Change: 63.79
Points earned: 23 | Balance: 273
--------------------------------
```

## Starting Data

| Menu item | Category | Price (EGP) | Stock |
|---|---|---:|---:|
| Latte | Drink | 37.50 | 50 |
| Espresso | Drink | 30.00 | 50 |
| Croissant | Food | 40.00 | 20 |
| Cheesecake | Dessert | 65.00 | 8 |
| Water | Drink | 10.00 | 100 |

| Customer | Points | Tier |
|---|---:|---|
| Ahmed | 120 | Regular |
| Mona | 250 | Silver |
| Omar | 600 | Gold |

## Design

- **Dynamic arrays:** the menu, customers, and the 7 × N weekly sales table are heap arrays that double in capacity when full, with manual `new[]` / `delete[]` and full cleanup on exit.
- **Pointers:** lookups return pointers (`findStock`, `findPrice`) and `nullptr` for unknown IDs. The cart is four parallel arrays freed on every exit path.
- **Type safety:** `enum class` for category, size, order type, payment, tier, and menu options.
- **Business rules as constants:** every rate and limit is a named `const` at the top of `main.cpp`.
- **Input validation:** `readInt`, `readDouble`, `readYesNo`, and `readName` re-prompt on invalid input and exit cleanly on end of input.
- **Recursion:** the receipt check digit uses a recursive digit sum.

## Limitations

- All data is in memory and is lost when the program exits.
- The order hour is typed in, not read from the system clock.
- Single cashier, single terminal.

## Author

Abdelrahman Mohamed — Software Engineering Foundations Diploma, Simulation Academy
