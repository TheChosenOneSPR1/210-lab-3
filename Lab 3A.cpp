#include <iostream>
#include <string>
#include <vector>
#include <limits>
using namespace std;

struct Restaurant {
    string name;
    string address;
    string cuisine;
    double rating; 
    int priceLevel; 
    bool isOpen;  
};

Restaurant inputRestaurant(int idx) {
    Restaurant r;

    cout << "\n--- Restaurant " << idx << " ---\n";

    cout << "Name: ";
    getline(cin, r.name);

    cout << "Address: ";
    getline(cin, r.address);

    cout << "Cuisine (e.g. Italian, Mexican): ";
    getline(cin, r.cuisine);

    cout << "Rating (0.0 - 5.0): ";
    cin >> r.rating;

    cout << "Price level (1=$ .. 4=$$$$): ";
    cin >> r.priceLevel;

    char openChar;
    cout << "Open now? (y/n): ";
    cin >> openChar;
    r.isOpen = (openChar == 'y' || openChar == 'Y');

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return r;
}

void printRestaurant(const Restaurant& r) {
    cout << "\n============================\n";
    cout << r.name << "  ";
    for (int i = 0; i < r.priceLevel; i++) cout << '$';
    cout << "\n" << r.address << "\n";
    cout << "Cuisine: " << r.cuisine << "\n";
    cout << "Rating : " << r.rating << " / 5.0\n";
    cout << "Status : " << (r.isOpen ? "Open" : "Closed") << "\n";
}

int main() {
    cout << "Restaurant Manager (struct practice)\n";

    int count;
    cout << "\nHow many restaurants do you want to enter? (at least 4): ";
    cin >> count;
    if (count < 4) {
        cout << "Ok, let's do 4.\n";
        count = 4;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    vector<Restaurant> list;
    list.reserve(count);

    for (int i = 1; i <= count; i++) {
        Restaurant r = inputRestaurant(i);
        list.push_back(r);
    }

    cout << "\n=== Your Restaurants ===\n";
    for (const auto& r : list) {
        printRestaurant(r);
    }

    double sum = 0.0;
    int openCount = 0;
    for (const auto& r : list) {
        sum += r.rating;
        if (r.isOpen) openCount++;
    }

    if (!list.empty()) {
        cout << "\nAverage rating: " << (sum / list.size()) << "\n";
    }
    cout << "Open right now: " << openCount << " / " << list.size() << "\n";

    return 0;
}
