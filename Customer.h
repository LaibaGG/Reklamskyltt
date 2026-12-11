#ifndef CUSTOMER_H
#define CUSTOMER_H

#include <string>
#include <vector>

class Customer {
private:
    std::string name;
    int weight;
    std::vector<std::string> messages;
    int timesShown;

public:
    Customer(const std::string& name, int weight, const std::vector<std::string>& messages);

    std::string getName() const;
    int getWeight() const;
    const std::vector<std::string>& getMessages() const;
    int getTimesShown() const;

    void incrementTimesShown();
    std::string getRandomMessage() const;
};

#endif