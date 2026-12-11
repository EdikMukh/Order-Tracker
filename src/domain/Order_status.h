#pragma once
#include <string>

enum class OrderStatus {
    created   = 0,
    approved  = 1,
    completed = 2,
    cancelled = 3
};

// Допоміжна функція для виводу статусу у вигляді тексту
inline std::string status_to_string(OrderStatus s) {
    switch (s) {
        case OrderStatus::created:   return "created";
        case OrderStatus::approved:  return "approved";
        case OrderStatus::completed: return "completed";
        case OrderStatus::cancelled: return "cancelled";
    }
    return "unknown";
}