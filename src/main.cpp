#include <iostream>
#include <vector>
#include <sstream>
#include <algorithm>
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
        Item(string item_name="", int item_weight_g=-1, double item_price_e=-1, int item_count=-1) : 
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
    /*
        JSON parser
    */
    if (item.name == "json") {
        cout << "Enter item information in json format: ";
        string json_item_str;
        getline(in, json_item_str);
        
        /*
            Check if valid json format, if not then ask user to enter json again
        */
        size_t name_key_pos = 0;
        while (
            json_item_str[0] != '{' ||
            json_item_str[json_item_str.size() - 1] != '}' ||

            (name_key_pos = json_item_str.find("\"Name\"")) == string::npos ||
            json_item_str.find("\"Weight\"") == string::npos ||
            json_item_str.find("\"Price\"") == string::npos ||
            json_item_str.find("\"Count\"") == string::npos
        ) {
            cout << "Invalid format. Try again: ";
            getline(in, json_item_str);
        }

        /*
            If name value has commas, remove them and store their relative index
        */
        size_t colon_pos = json_item_str.find(":", name_key_pos);
        size_t quote_start = json_item_str.find("\"", colon_pos);
        size_t quote_end = json_item_str.find("\"", quote_start + 1);

        // Get the names value substring
        string name_val = json_item_str.substr(quote_start + 1, quote_end - quote_start - 1);

        // Store the positions of all commas in the name value
        vector<size_t> comma_positions;
        for (size_t i = 0; i < name_val.size(); i++) {
            if (name_val[i] == ',') {
                comma_positions.push_back(i);
            }
        }

        // Remove all ',' and modify the json_item_str
        remove_char(name_val, ',');
        json_item_str.replace(quote_start + 1, quote_end - quote_start - 1, name_val);

        /*
            Parse the json string
        */
        // Remove '{' from start, and '}' from end
        stringstream json_item_ss(json_item_str.substr(1, json_item_str.size() - 2));
        string key_val_str;
        
        // Split json string at every comma
        while (getline(json_item_ss, key_val_str, ',')) {
            trim_start_end(key_val_str); // Trim white space from start and enb
            remove_char(key_val_str, '"'); // Remove all quotes

            // Verify key_val has a colon, if not the error
            size_t col_pos = key_val_str.find(':');
            if (col_pos == string::npos) {
                in.setstate(ios::failbit);
                return in;
            }

            // Add removed commas from name value back to original positions
            size_t name_key = key_val_str.find("Name:");
            if (name_key != string::npos) {
                for (int i = comma_positions.size() - 1; i >= 0; i--) {
                    key_val_str.insert(
                        key_val_str.begin() +
                        col_pos +
                        comma_positions[i], ','
                    );
                }
            }

            // Split at ':' to get key and value
            string key = key_val_str.substr(0, col_pos);
            string value = key_val_str.substr(col_pos + 1);

            // Add value to corresponging item object properties
            if (key == "Name") {
                item.name = value;
            } else {
                remove_char(value, ' ');
            }

            stringstream value_ss(value);
            if (key == "Weight")
            {
                int weight_val;
                value_ss >> weight_val;
                item.weight_grams = weight_val;
            }
            else if (key == "Price")
            {
                double price_val;
                value_ss >> price_val;
                item.price_euro = price_val;
            }
            else if (key == "Count")
            {
                int count_val;
                value_ss >> count_val;
                item.count = count_val;
            }
        }

        return in;
    }

    cout << "Enter item weight (grams): ";
    while (!read_num_secure(item.weight_grams) || item.weight_grams < 0) {
        cout << "Invalid. Try again: ";
    }

    cout << "Enter item price (euro): ";
    while (!read_num_secure(item.price_euro) || item.price_euro < 0) {
        cout << "Invalid. Try again: ";
    }

    cout << "Enter item amount: ";
    while (!read_num_secure(item.count) || item.count < 0) {
        cout << "Invalid. Try again: ";
    }

    return in;
}

ostream &operator<<(ostream &out, const Item &item)
{
    out << "{ "
        << "\"Name\":\"" << item.name << "\", "
        << "\"Weight\":" << item.weight_grams << ", "
        << "\"Price\":" << item.price_euro << ", "
        << "\"Count\":" << item.count
        << " }";

    return out;
}

bool Item::operator<(const Item &item2) const
{
    if (weight_grams > 0 && item2.weight_grams > 0) {
        return price_euro / (weight_grams * 1000) <
            item2.price_euro / (item2.weight_grams * 1000);
    }
    return false;
}

void sort_items(vector<Item> &items)
{
    sort(items.begin(), items.end(), [](const Item &i1, const Item &i2) {
        return i1 < i2;
    });
}
void print_items(vector<Item> items)
{
    double net_worth_sum = 0;
    for (size_t i = 0; i < items.size(); i++) {
        cout << i + 1 << ". " << items[i] << endl;
        net_worth_sum += items[i].getPrice();
    }
    cout << "Net worth: " << net_worth_sum << endl;
}

int main()
{
    vector<Item> items;

    while (true)
    {
        cout << "Enter item name or \"stop\" or \"json\": ";
        string command_name;
        getline(cin, command_name);

        if (command_name == "stop") {
            break;
        }

        Item new_item(command_name);
        cin >> new_item;
        if (cin.fail()) {
            cout << "Error" << endl;
            return 1;
        }

        items.push_back(new_item);
    }

    if (items.size() == 0) {
        cout << "No items :(" << endl;
        return 0;
    }

    sort_items(items);
    print_items(items);

    cout << "Enter item index to change its price " << "(1-" << items.size() << "): ";
    int item_index = 0;
    while (!read_num_secure(item_index) || item_index <= 0 || item_index > items.size()) {
        cout << "Invalid. Try again: ";
    }

    cout << "Enter new price: ";
    double new_price = 0;
    while (!read_num_secure(new_price) || new_price < 0) {
        cout << "Invalid. Try again: ";
    }

    items[item_index - 1].setPrice(new_price);
    sort_items(items);
    print_items(items);

    return 0;
}