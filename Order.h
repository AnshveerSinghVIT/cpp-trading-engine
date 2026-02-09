#ifndef ORDER_H
#define ORDER_H

#include <cstdint> // For uint64_t

enum class OrderType { Buy, Sell };

struct Order {
    uint64_t id;         // Unique Order ID
    double price;        // Price
    double quantity;     // Quantity
    OrderType type;      // Buy or Sell
    uint64_t userId;     // Who placed it
};

#endif //ORDER_H