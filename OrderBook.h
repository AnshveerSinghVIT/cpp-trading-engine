#ifndef ORDERBOOK_H
#define ORDERBOOK_H

#include <map>
#include <vector>
#include <iostream>
#include "Order.h" // Links to the file you just made

class OrderBook {
    // Bids = Buy orders. Sorted Highest to Lowest (Desire to pay MORE is better)
    std::map<double, std::vector<Order>, std::greater<double>> bids;

    // Asks = Sell orders. Sorted Lowest to Highest (Desire to sell CHEAP is better)
    std::map<double, std::vector<Order>> asks;

public:
    // Function to add an order to the book
    void addOrder(const Order& order) {
        if (order.type == OrderType::Buy) {
            bids[order.price].push_back(order);
        } else {
            asks[order.price].push_back(order);
        }
    }

// ------------------------------------------------------------------
    // The Matching Engine
    // Returns: { SharesTraded, TotalMoneySpent }
    // ------------------------------------------------------------------
    std::pair<int, double> matchOrder() {
        int totalQty = 0;
        double totalCost = 0.0;

        // While there are orders on BOTH sides
        while (!bids.empty() && !asks.empty()) {

            auto bestBidIt = bids.begin();
            auto bestAskIt = asks.begin();

            double bestBidPrice = bestBidIt->first;
            double bestAskPrice = bestAskIt->first;

            // If Bid is LESS than Ask, no trade.
            if (bestBidPrice < bestAskPrice) {
                break;
            }

            // MATCH FOUND!
            std::vector<Order>& bidOrders = bestBidIt->second;
            std::vector<Order>& askOrders = bestAskIt->second;

            Order& bid = bidOrders.front();
            Order& ask = askOrders.front();

            // Calculate trade quantity
            double tradeQty = std::min(bid.quantity, ask.quantity);

            // CRITICAL FIX: The trade happens at the ASK price (The Seller's Price)
            // This is where you save money!
            double actualTradePrice = bestAskPrice;
            double tradeValue = tradeQty * actualTradePrice;

            // Update our totals
            totalQty += tradeQty;
            totalCost += tradeValue;

            std::cout << ">>> TRADE EXECUTED: " << tradeQty << " @ $" << actualTradePrice
                      << " (Total: $" << tradeValue << ")\n";

            // Update quantities in the book
            bid.quantity -= tradeQty;
            ask.quantity -= tradeQty;

            // Remove filled orders
            if (bid.quantity == 0) {
                bidOrders.erase(bidOrders.begin());
                if (bidOrders.empty()) bids.erase(bestBidIt);
            }
            if (ask.quantity == 0) {
                askOrders.erase(askOrders.begin());
                if (askOrders.empty()) asks.erase(bestAskIt);
            }
        }

        return {totalQty, totalCost}; // Return BOTH numbers
    }

    // Function to see what's happening (Visual Debug)
    void printBook() {
        std::cout << "\n--- ORDER BOOK SNAPSHOT ---\n";

        std::cout << "ASKS (Sellers):\n";
        for (auto it = asks.rbegin(); it != asks.rend(); ++it) { // Iterate backwards
            double price = it->first;
            double totalQty = 0;
            // Sum up all orders at this price
            for (const auto& order : it->second) {
                totalQty += order.quantity;
            }
            std::cout << "  $" << price << "  |  " << totalQty << " shares\n";
        }

        std::cout << "----------------------------\n";

        std::cout << "BIDS (Buyers):\n";
        for (const auto& [price, orders] : bids) {
            double totalQty = 0;
            for (const auto& order : orders) {
                totalQty += order.quantity;
            }
            std::cout << "  $" << price << "  |  " << totalQty << " shares\n";
        }
        std::cout << "----------------------------\n";
    }
};

#endif //ORDERBOOK_H