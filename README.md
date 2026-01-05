# Moye Moye Pizza House (Console)

This is a small C++ console project that simulates a pizza shop with admin controls and three customer flows (home delivery, walk-in, and dine-in). Orders are recorded to text files, and a tiny graph with Dijkstra’s algorithm is used to estimate delivery distance/charges between six towns.

## Project contents
- `fastfood.cpp` — main source with admin login, customer flows, and graph utilities.
- `admin.txt` — admin credentials (one value per line).
- `menu.txt` — starter menu items and prices; admin option 1 appends new items here.
- `regCustomers.txt` — registered customer accounts (name, contact, password triplets).
- `customers.txt` — log of orders captured during a run.
- `salesRecord.txt` — placeholder for sales analysis (shown from the admin menu).
- `cus.txt` — unused/empty scratch file.
- `fastfood` — compiled binary (may appear after building).

## Build
Requires a C++17 compiler (e.g., `g++`). Build from the project root:

```bash
g++ -std=c++17 fastfood.cpp -o fastfood
```

Keep all the `.txt` data files in the same directory as the binary so reads/writes succeed.

## Run
From the project root after building:

```bash
./fastfood
```

You will see the banner and menu, then choose admin or customer.

### Admin flow
1. Choose option `1` when asked (admin vs customer).
2. Enter the admin ID and password. Defaults from `admin.txt`:
   - ID: `22cs661`
   - Password: `@bdull@h661`
3. After login, use the menu to append menu items, view sales records, or view customer logs.

### Customer flow
1. Choose option `2` when asked (admin vs customer).
2. Pick `1` to register or `2` to log in. Registration writes name/contact/password triplets to `regCustomers.txt`.
3. After login, choose the customer type:
   - `1` Home delivery (delivery charge is distance × 30, distance from Dijkstra result)
   - `2` Walk-in (prioritized by age)
   - `3` Dine-in (queued by arrival)
4. Orders are appended to `customers.txt` for record-keeping.

## Notes and assumptions
- The delivery graph has 6 towns; source node is town1 (the shop). Distances are hard-coded in `setingTowns()`.
- File names are case-sensitive on some systems; keep the provided names exactly.
- `salesRecord.txt` currently ships empty; admin option 4 simply prints its contents.

## Pushing to GitHub (one-time setup)
1. In this folder, initialize git and add files:
   ```bash
   git init
   git status
   git add .
   git commit -m "Add pizza ordering console app"
   ```
2. Create a new GitHub repo (via the GitHub UI) and copy its HTTPS URL.
3. Point this local repo at GitHub and push:
   ```bash
   git branch -M main
   git remote add origin <YOUR-REPO-URL>
   git push -u origin main
   ```
4. On later changes, use `git add .`, `git commit -m "..."`, and `git push`.

## Optional cleanup
Add a `.gitignore` to exclude the compiled binary (e.g., a line containing `fastfood`) to keep the repo source-only.
