# Cash Flow Minimization

## Problem Statement

A group of friends went on a trip and spent money on behalf of each other.

Each transaction is represented as:

```text
Person A owes Person B amount X
```

Over time, these transactions create a complicated network of debts.

Some people both receive and pay money, creating unnecessary intermediate transactions.

The goal is to simplify all debts into the minimum possible number of direct transactions while keeping everyone's final balance correct.

---

# Objective

Return a new optimized list of transactions such that:

- Every person's final balance becomes zero
- Total money paid and received remains unchanged
- Number of transactions is minimized

---

# Example 1

## Input

```cpp
[
    {"Tom", "Jerry", "1000"},
    {"Jerry", "Spike", "1000"},
    {"Spike", "Tom", "500"}
]
```

---

# Step 1: Calculate Net Balance

## Tom

- Pays Jerry 1000
- Receives 500 from Spike

```text
Tom = -500
```

Tom must pay 500.

---

## Jerry

- Receives 1000 from Tom
- Pays 1000 to Spike

```text
Jerry = 0
```

Jerry is already settled.

---

## Spike

- Receives 1000 from Jerry
- Pays 500 to Tom

```text
Spike = +500
```

Spike should receive 500.

---

# Final Net Balances

| Person | Balance |
|---|---|
| Tom | -500 |
| Jerry | 0 |
| Spike | +500 |

---

# Step 2: Optimize Transactions

Original chain:

```text
Tom -> Jerry -> Spike
```

Jerry cancels out completely.

Optimized transaction:

```text
Tom -> Spike : 500
```

---

# Output

```cpp
[
    {"Tom", "Spike", "500"}
]
```

---

# Example 2

## Input

```cpp
[
    {"Alice", "Bob", "4000"},
    {"Bob", "Charlie", "2000"},
    {"Charlie", "David", "1000"},
    {"David", "Alice", "500"}
]
```

---

# Net Balances

| Person | Balance |
|---|---|
| Alice | -3500 |
| Bob | +2000 |
| Charlie | +1000 |
| David | +500 |

---

# Optimized Transactions

```text
Alice -> Bob : 2000
Alice -> Charlie : 1000
Alice -> David : 500
```

---

# Algorithm Used

This solution uses:

- Greedy Algorithm
- HashMap
- Two Pointer Technique

---

# Data Structures Used

## 1. unordered_map

Used to store net balances.

```cpp
unordered_map<string, long long> balance;
```

### Purpose

Stores:

```text
person -> net balance
```

Example:

```text
Tom -> -500
Spike -> +500
```

---

## 2. Vector

Used for:

- Debtors
- Creditors
- Final Answer

```cpp
vector<pair<string, long long>>
```

and

```cpp
vector<vector<string>>
```

---

# Core Concept

For every transaction:

```text
A pays B amount X
```

We update balances as:

```cpp
balance[A] -= X;
balance[B] += X;
```

---

# Meaning of Balance

| Balance | Meaning |
|---|---|
| Negative | Person must pay money |
| Positive | Person should receive money |
| Zero | Already settled |

---

# Complete Algorithm

## Step 1: Compute Net Balances

Traverse all transactions.

For each transaction:

```cpp
balance[giver] -= amount;
balance[receiver] += amount;
```

---

## Step 2: Separate Debtors and Creditors

If balance is:

### Negative

Store in debtor list.

### Positive

Store in creditor list.

---

## Step 3: Greedy Settlement

Use two pointers:

- One for debtors
- One for creditors

Transfer:

```cpp
min(debt, credit)
```

Update both balances.

Move pointer when balance becomes zero.

---

# Why Greedy Works

At every step:

- Settle the maximum possible amount immediately
- Reduce pending balances quickly
- Eliminate unnecessary middle transactions

---

# Time Complexity

Suppose:

- N = number of transactions
- P = number of people

## Balance Calculation

```text
O(N)
```

## Settlement

```text
O(P)
```

## Overall Complexity

```text
O(N + P)
```

---

# Space Complexity

```text
O(P)
```

For storing balances, debtors, and creditors.

---

# Complete C++ Code

```cpp
#include <bits/stdc++.h>
using namespace std;

vector<vector<string>> minimizeCashFlow(
    vector<vector<string>>& transactions
) {

    unordered_map<string, long long> balance;

    // Step 1: Calculate net balances
    for (auto &t : transactions) {

        string giver = t[0];
        string receiver = t[1];
        long long amount = stoll(t[2]);

        balance[giver] -= amount;
        balance[receiver] += amount;
    }

    // Step 2: Separate debtors and creditors
    vector<pair<string, long long>> debtors;
    vector<pair<string, long long>> creditors;

    for (auto &p : balance) {

        if (p.second < 0) {
            debtors.push_back({p.first, -p.second});
        }

        else if (p.second > 0) {
            creditors.push_back({p.first, p.second});
        }
    }

    // Step 3: Greedy settlement
    vector<vector<string>> result;

    int i = 0;
    int j = 0;

    while (i < debtors.size() &&
           j < creditors.size()) {

        long long settled =
            min(debtors[i].second,
                creditors[j].second);

        result.push_back({
            debtors[i].first,
            creditors[j].first,
            to_string(settled)
        });

        debtors[i].second -= settled;
        creditors[j].second -= settled;

        if (debtors[i].second == 0)
            i++;

        if (creditors[j].second == 0)
            j++;
    }

    return result;
}
```

---

# Dry Run

## Input

```cpp
[
    {"A", "B", "100"},
    {"B", "C", "50"}
]
```

---

# Balances

| Person | Balance |
|---|---|
| A | -100 |
| B | +50 |
| C | +50 |

---

# Debtors

```text
A -> 100
```

# Creditors

```text
B -> 50
C -> 50
```

---

# Settlement

```text
A -> B : 50
A -> C : 50
```

All balances become zero.

---

# Key Takeaway

This problem converts:

```text
Complex debt graph
```

into:

```text
Simplified direct settlements
```

by using net balances and greedy matching.
