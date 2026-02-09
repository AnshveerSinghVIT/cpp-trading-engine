#ifndef WALLET_H
#define WALLET_H

#include <map>
#include <string>
#include <iostream>

class Wallet {
    double cashBalance;
    std::map<std::string, int> holdings; // Symbol -> Quantity (e.g., "IBM" -> 10)

public:
    Wallet() : cashBalance(10000.00) {} // Start with $10k

    // CHANGED: Now accepts 'totalCost' instead of 'price per share'
    void processBuy(std::string symbol, double totalCost, int quantity) {
        if (cashBalance >= totalCost) {
            cashBalance -= totalCost; // Deduct the REAL amount
            holdings[symbol] += quantity;
            std::cout << "[WALLET] Bought " << quantity << " " << symbol
                      << " for $" << totalCost << ". Cash left: $" << cashBalance << "\n";
        } else {
            std::cout << "[WALLET] INSUFFICIENT FUNDS! Needed $" << totalCost << "\n";
        }
    }

    void processSell(std::string symbol, double price, int quantity) {
        if (holdings[symbol] >= quantity) {
            double revenue = price * quantity;
            cashBalance += revenue;
            holdings[symbol] -= quantity;
            std::cout << "[WALLET] Sold " << quantity << " " << symbol << ". New Balance: $" << cashBalance << "\n";
        } else {
            std::cout << "[WALLET] REJECTED: You don't own enough " << symbol << "!\n";
        }
    }

    void printPortfolio() {
        std::cout << "\n=== MY PORTFOLIO ===\n";
        std::cout << "Cash: $" << cashBalance << "\n";
        for (auto const& [symbol, qty] : holdings) {
            std::cout << symbol << ": " << qty << " shares\n";
        }
        std::cout << "====================\n";
    }
};

#endif