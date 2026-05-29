#include <bits/stdc++.h>
#include <iostream>
using namespace std;

vector<vector<string>> minimizeCashFlow(vector<vector<string>>& transactions) {

    unordered_map<string, long long> balance;

    for (auto &t : transactions) {

        string giver = t[0];
        string receiver = t[1];
        long long amount = stoll(t[2]);

        balance[giver] -= amount;
        balance[receiver] += amount;
    }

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

    vector<vector<string>> result;

    int i = 0, j = 0;

    while (i < debtors.size() && j < creditors.size()) {

        long long settled =
            min(debtors[i].second, creditors[j].second);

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