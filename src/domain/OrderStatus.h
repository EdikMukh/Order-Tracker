#pragma once
#include <string>

using namespace std;

enum class OrderStatus {
    created = 0,
    approved = 1,
    completed = 2,
    cancelled = 3
};

// Допоміжні функції для збереження/читання з файлу
inline string status_to_string(OrderStatus status) {
    switch (status) {
        case OrderStatus::created:   return "created";
        case OrderStatus::approved:  return "approved";
        case OrderStatus::completed: return "completed";
        case OrderStatus::cancelled: return "cancelled";
        default:                     return "unknown";
    }
}

inline OrderStatus string_to_status(const string& str) {
    if (str == "approved")  return OrderStatus::approved;
    if (str == "completed") return OrderStatus::completed;
    if (str == "cancelled") return OrderStatus::cancelled;
    return OrderStatus::created; // за замовчуванням
}