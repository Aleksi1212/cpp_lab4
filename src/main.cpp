#include <iostream>
#include <vector>
#include "utils.hpp"

using namespace std;

class Item
{
    friend istream &operator>>(istream &in, Item &item);
    friend ostream &operator<<(ostream &out, const Item &item);

    private:
        string name;
        int weight_grams;
        double price_euro;
        int count;

    public:
        Item(string item_name="", int item_weight_g=0, double item_price_e=0.0, int item_count=0) : 
            name(item_name),
            weight_grams(item_weight_g),
            price_euro(item_price_e),
            count(item_count) {}

        bool operator<(const Item &item2) const;

        int getCount() { return count; }
        void setCount(int new_count) { count = new_count; }

        double getPrice() { return price_euro; }
        void setPrice(double new_price) { price_euro = new_price; }
};

istream &operator>>(istream &in, Item &item)
{
    cout << "Enter item name: ";
    getline(in, item.name);

    if (item.name == "stop") {
        return in;
    }

    cout << "Enter item weight (grams): ";
    while (!read_num_secure(item.weight_grams)) {
        cout << "NaN. Try again: ";
    }

    cout << "Enter item price (euro): ";
    while (!read_num_secure(item.price_euro)) {
        cout << "NaN. Try again: ";
    }

    cout << "Enter item amount: ";
    while (!read_num_secure(item.count)) {
        cout << "NaN. Try again: ";
    }

    return in;
}

ostream &operator<<(ostream &out, const Item &item)
{
    out << "{ "
        << "\"Name\":\"" << item.name << "\", "
        << "\"Weight\":\"" << item.weight_grams << "\", "
        << "\"Price\":\"" << item.price_euro << "\", "
        << "\"Count\":\"" << item.count << '"'
        << " }";

    return out;
}

bool Item::operator<(const Item &item2) const {
    if (weight_grams > 0 && item2.weight_grams > 0) {
        return price_euro / (weight_grams * 1000) <
            item2.price_euro / (item2.weight_grams * 1000);
    }
    return false;
}

int main()
{
    vector<Item> item_vec;

    
    // cin >> test_item;
    // cout << test_item << endl;

    return 0;
}