#include "Customer.h"
#include <stdexcept>
#include <cstdlib>

Customer::Customer(const std::string& name, int weight, const std::vector<std::string>& messages)
    : name(name), weight(weight), messages(messages), timesShown(0) {
    if (name.empty()) {
        throw std::invalid_argument("Kundnamn far inte vara tomt.");
    }
    if (weight <= 0) {
        throw std::invalid_argument("Vikten maste vara storre an 0 for kund: " + name);
    }
    if (messages.empty()) {
        throw std::invalid_argument("Kunden maste ha minst ett meddelande: " + name);
    }
}

std::string Customer::getName() const {
    return name;
}

int Customer::getWeight() const {
    return weight;
}

const std::vector<std::string>& Customer::getMessages() const {
    return messages;
}

int Customer::getTimesShown() const {
    return timesShown;
}

void Customer::incrementTimesShown() {
    timesShown++;
}

std::string Customer::getRandomMessage() const {
    int index = std::rand() % messages.size();
    return messages[index];
}