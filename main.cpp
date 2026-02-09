#include <iostream>
#include <string>
#include <vector>
#include <chrono> // For time
#include <thread> // For multi-threading
#include <mutex>  // For thread safety
#include "Wallet.h"
#include "OrderBook.h"
#include "MarketData.h"
#include "Secrets.h"
Wallet myWallet;

// THE SHARED RESOURCES
OrderBook book;
std::mutex bookMutex; // The "Traffic Light" for the book

// WORKER 1: The Market Data Fetcher
void marketUpdates(std::string symbol, std::string apiKey) {
    while (true) {
        // 1. Fetch Price (Takes time, so do it OUTSIDE the lock)
        std::cout << "\n[Fetcher] Checking price for " << symbol << "...\n";
        double price = MarketData::getPrice(symbol, apiKey);

        // --- FAIL-SAFE BLOCK ---
        // if (price == 0.0) {
        //     std::cout << "[Fetcher] API Error. Generating Simulated Price...\n";
        //     // Generate a random price between $150 and $160
        //     price = 150.0 + (rand() % 1000) / 100.0;
        // }

        // 2. Create the Order
        // Note: In a real system, we'd use a different ID for each order
        Order marketOrder = {100, price, 5, OrderType::Sell, 999};

        // 3. LOCK and Update Book (Critical Section)
        {
            std::lock_guard<std::mutex> lock(bookMutex); // RED LIGHT ON
            std::cout << "[Fetcher] Market Seller adding order at $" << price << "\n";
            book.addOrder(marketOrder);

            // Run matching immediately after update
            book.matchOrder();
        } // RED LIGHT OFF (lock_guard automatically unlocks here)

        // 4. Sleep for 5 seconds to avoid banning
        std::this_thread::sleep_for(std::chrono::seconds(5));
    }
}

int main() {
    //ALPHA: MWG5WVLUWHX6HJJZ
    std::string apiKey = API_KEY; // <--- PUT KEY HERE
    std::string symbol = "IBM";

    std::cout << "--- STARTING MULTI-THREADED ENGINE ---\n";
    std::cout << "Type 'buy' to place an order, or 'exit' to quit.\n";

    // Start the Background Thread
    std::jthread dataThread(marketUpdates, symbol, apiKey);

    // WORKER 2: The User Input (Main Thread)
    while (true) {
        std::string command;
        std::cin >> command;

        if (command == "exit") break;

        if (command == "buy") {
            double userLimitPrice;
            std::cout << "Enter Buy Limit Price: ";
            std::cin >> userLimitPrice;

            // You want to buy at userLimitPrice (e.g., $300)
            Order myOrder = {1, userLimitPrice, 10, OrderType::Buy, 101};

            {
                std::lock_guard<std::mutex> lock(bookMutex);

                // 1. Add order
                book.addOrder(myOrder);

                // 2. RUN ENGINE and get result pair
                // result.first = Quantity, result.second = Total Cost
                std::pair<int, double> result = book.matchOrder();

                // 3. SETTLE
                if (result.first > 0) {
                    // Calculate savings
                    double worstCaseCost = result.first * userLimitPrice;
                    double actualCost = result.second;
                    double moneySaved = worstCaseCost - actualCost;

                    std::cout << "\n[Settlement] Trade Confirmed!\n";
                    std::cout << "   Shares: " << result.first << "\n";
                    std::cout << "   Cost:   $" << actualCost << "\n";
                    std::cout << "   SAVED:  $" << moneySaved << " (Price Improvement)\n";

                    // Send the ACTUAL COST to the wallet
                    myWallet.processBuy(symbol, actualCost, result.first);
                } else {
                    std::cout << "[OrderBook] No match found. Order is pending.\n";
                }

                myWallet.printPortfolio();
            }
        }
    }

    return 0;
}