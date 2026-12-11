#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
#include "Customer.h"
#include "AdDisplay.h"

void printAllCustomers(const AdDisplay& display) {
    std::cout << "\n--- REGISTRERADE KUNDER ---\n";
    for (const Customer& c : display.getCustomers()) {
        std::cout << "Kund: " << c.getName() << " (Vikt: " << c.getWeight() << ")\n";
        for (const std::string& msg : c.getMessages()) {
            std::cout << "  - \"" << msg << "\"\n";
        }
    }
}

void printStatistics(const AdDisplay& display) {
    std::cout << "\n--- STATISTIK ---\n";
    int totalViews = 0;
    for (const Customer& c : display.getCustomers()) {
        totalViews += c.getTimesShown();
    }

    for (const Customer& c : display.getCustomers()) {
        double percent = (totalViews > 0) ? (100.0 * c.getTimesShown() / totalViews) : 0.0;
        std::cout << c.getName() << ": " << c.getTimesShown()
                  << " visningar (" << percent << "%)\n";
    }
    std::cout << "Totalt antal visningar: " << totalViews << "\n";
}

void showSingleAd(AdDisplay& display) {
    std::string customerName;
    std::string message;

    if (display.selectNextAd(customerName, message)) {
        std::cout << "\n[SKYLT - " << display.getDisplayDuration() << " sek] "
                  << customerName << ": \"" << message << "\"\n";
    } else {
        std::cout << "\nFel: Inga kunder tillgangliga.\n";
    }
}

void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    AdDisplay display(20);

    try {
        display.addCustomer(Customer(
            "Hederlige Harrys Bilar", 5000,
            {"Kop bil hos Harry", "En god bilaffar (for Harry)", "Hederlige Harrys Bilar"}
        ));
        display.addCustomer(Customer(
            "Farmor Ankas Pajer", 3000,
            {"Kop paj hos Farmor Anka", "Skynda innan Marten atit alla pajer"}
        ));
        display.addCustomer(Customer(
            "Svarte Petters Svartbyggen", 1500,
            {"Lat Petter bygga at dig", "Bygga svart? Ring Petter"}
        ));
        display.addCustomer(Customer(
            "Langbens detektivbyra", 4000,
            {"Mysterier? Ring Langben", "Langben fixar biffen"}
        ));
        display.addCustomer(Customer(
            "IOTs Reklambyra", 1000,
            {"Synas har? IOTs Reklambyra"}
        ));
    } catch (const std::invalid_argument& e) {
        std::cerr << "Fel vid inlasning av startdata: " << e.what() << "\n";
        return 1;
    }

    bool running = true;
    while (running) {
        std::cout << "\n=== DIGITAL REKLAMSKYLT ===\n";
        std::cout << "1. Visa alla kunder och meddelanden\n";
        std::cout << "2. Kor en enskild visning\n";
        std::cout << "3. Simulerad serie visningar\n";
        std::cout << "4. Visa statistik\n";
        std::cout << "0. Avsluta\n";
        std::cout << "Val: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cout << "Ogiltigt val! Ange en siffra.\n";
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1:
                printAllCustomers(display);
                break;
            case 2:
                showSingleAd(display);
                break;
            case 3: {
                std::cout << "Hur manga visningar vill du simulera? ";
                int count;
                if (!(std::cin >> count) || count <= 0) {
                    std::cout << "Ogiltigt antal! Ange ett positivt heltal.\n";
                    clearInputBuffer();
                } else {
                    for (int i = 0; i < count; ++i) {
                        showSingleAd(display);
                    }
                }
                break;
            }
            case 4:
                printStatistics(display);
                break;
            case 0:
                running = false;
                std::cout << "Avslutar programmet...\n";
                break;
            default:
                std::cout << "Ogiltigt menyval. Forsok igen.\n";
                break;
        }
    }

    return 0;
}