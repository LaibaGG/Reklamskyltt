#ifndef ADDISPLAY_H
#define ADDISPLAY_H

#include "Customer.h"
#include <vector>
#include <string>

class AdDisplay {
private:
    std::vector<Customer> customers;
    int lastCustomerIndex;
    int displayDurationSeconds;

public:
    AdDisplay(int durationSeconds = 20);

    void addCustomer(const Customer& customer);
    const std::vector<Customer>& getCustomers() const;
    int getDisplayDuration() const;

    bool selectNextAd(std::string& outCustomerName, std::string& outMessage);
};

#endif