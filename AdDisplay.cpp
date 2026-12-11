#include "AdDisplay.h"
#include <cstdlib>

AdDisplay::AdDisplay(int durationSeconds)
    : lastCustomerIndex(-1), displayDurationSeconds(durationSeconds) {}

void AdDisplay::addCustomer(const Customer& customer) {
    customers.push_back(customer);
}

const std::vector<Customer>& AdDisplay::getCustomers() const {
    return customers;
}

int AdDisplay::getDisplayDuration() const {
    return displayDurationSeconds;
}

bool AdDisplay::selectNextAd(std::string& outCustomerName, std::string& outMessage) {
    if (customers.empty()) {
        return false;
    }

    if (customers.size() == 1) {
        lastCustomerIndex = 0;
        customers[0].incrementTimesShown();
        outCustomerName = customers[0].getName();
        outMessage = customers[0].getRandomMessage();
        return true;
    }

    int totalWeight = 0;
    for (int i = 0; i < static_cast<int>(customers.size()); ++i) {
        if (i != lastCustomerIndex) {
            totalWeight += customers[i].getWeight();
        }
    }

    int randomPick = (std::rand() % totalWeight) + 1;
    int cumulativeWeight = 0;

    for (int i = 0; i < static_cast<int>(customers.size()); ++i) {
        if (i == lastCustomerIndex) {
            continue;
        }

        cumulativeWeight += customers[i].getWeight();
        if (randomPick <= cumulativeWeight) {
            lastCustomerIndex = i;
            customers[i].incrementTimesShown();
            outCustomerName = customers[i].getName();
            outMessage = customers[i].getRandomMessage();
            return true;
        }
    }

    return false;
}