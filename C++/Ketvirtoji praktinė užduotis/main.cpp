#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <cstdlib>

using namespace std;

struct menuItemType {
    string menuItem;
    double menuPrice;
};
struct orderItemCount {
    int orderCount;
    string orderItem;
    double orderPrice;
};

void getData(vector<menuItemType>& menu) ;
void showMenu(const vector<menuItemType>& menu);
void getOrder(vector<orderItemCount>& order, const vector<menuItemType>& menu);
void clearScreen();
void showOrder(const vector<orderItemCount>& order);
void printOrder(const vector<orderItemCount>& order);
void printCheck (const vector<orderItemCount>& order);


int main() {
    int meniu; int i=0;
    vector<menuItemType> menu;
    vector<orderItemCount> order;

    getData(menu);

    cout<<"---------------Sveiki atvyko i Restorano---------------\n";
    showMenu(menu);
    cout<<endl;
    getOrder(order, menu);
        clearScreen();
            printOrder(order);
            printCheck(order);
cout <<"\n  Aciu kad naudojates musu paslaugus"<<endl; return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getData(vector<menuItemType>& menu) {
    ifstream fin("meniu.txt");
    if (!fin.is_open()) {
        cout << "Nepavyko atidaryti failo.\n";
        perror("Reason");
        return;
    }

    menuItemType type;
    while (getline(fin, type.menuItem, ',') && fin >> type.menuPrice) {
        fin >> ws;
        menu.push_back(type);
    }


}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showMenu(const vector<menuItemType>& menu) {
size_t l = 0;
int i=0;
    for (const menuItemType& type : menu) {
        if (type.menuItem.length() > l)
            l = type.menuItem.length();
    }
    if (l<21) {l=21;}
    cout << fixed << setprecision(2);
    cout <<" Nr. | Patiekalo pavadinimas";
    for (int j = 0; j < l-21; j++) {cout<<" ";}
    cout <<"   Kaina (EUR)\n";
    for (const menuItemType& type : menu){
        cout << setw(3)<<++i<<". | "<< type.menuItem;
        for (int j = 0; j < l-type.menuItem.length(); j++) {cout<<" ";}
        cout << " | " << type.menuPrice << endl;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getOrder(vector<orderItemCount>& order, const vector<menuItemType>& menu) {
    int choice, m, n;
    while (true) {
        showOrder(order);
        cout<<endl;
        cout << "\n1 - Uzsakyti";
        cout << "\n2 - Pasalinti";
        cout << "\n0 - Baigti\n";
        cin >> m;
        if (m == 0) break;
        if (m == 1) {
            cout << "\n1 - "<<(int)menu.size()<<" uzsakyti\n";
            cin >> choice;
            if (choice < 1 || choice > (int)menu.size()) {
                cout << "Blogas pasirinkimas\n";
                continue;
            }
            cout << "Kiek?\n";
            cin >> n;
            if (n < 1) {
                cout << "Blogas kiekis\n";
                continue;
            }

            const menuItemType& chosen = menu[choice - 1];

            bool found = false;
            for (orderItemCount& o : order) {
                if (o.orderItem == chosen.menuItem) {
                    o.orderCount += n;
                    found = true;
                    break;
                }
            }
            if (!found)
                order.push_back({n, chosen.menuItem, chosen.menuPrice});

        }
        if (m == 2) {
            if (!order.empty()) {
                size_t l = 0;
                for (const orderItemCount& o : order)
                    if (o.orderItem.length() > l)
                        l = o.orderItem.length();

                double total = 0;
                cout << fixed << setprecision(2);
                for (const orderItemCount& o : order){
                    double sum = o.orderCount * o.orderPrice;
                    total += sum;
                    cout << setw(3)<<o.orderCount<<". | "<< o.orderItem;
                    for (int j = 0; j < l-o.orderItem.length(); j++) {cout<<" ";}
                    cout << " | " << sum << endl;
                }
                cout << "\n1 - "<<(int)order.size()<<" pasalinti\n";
                cin >> choice;
                if (choice < 1 || choice > (int)order.size()) {
                    cout << "Blogas pasirinkimas\n";
                    continue;
                }
                order.erase(order.begin() + choice -1);
                cout<<"\nPasalintas\n";
            }else {cout<<"Uzsakymas yra tuscias\n";}
        }
        clearScreen();
        showMenu(menu);
        cout<<endl;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void clearScreen() {
    cout << string(50, '\n');
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showOrder(const vector<orderItemCount>& order) {
    size_t l = 0; int i=1;
    for (const orderItemCount& o : order)
        if (o.orderItem.length() > l)
            l = o.orderItem.length();
    if (!order.empty()) {
        cout<<" Nr. | Kiekis | Uzsakymas\n";
    }
    double total = 0;
    cout << fixed << setprecision(2);
    for (const orderItemCount& o : order){
        double sum = o.orderCount * o.orderPrice;
        total += sum;
        cout << setw(3)<<++i<<". | " << setw(5)<<o.orderCount<<". | "<< o.orderItem;
        for (int j = 0; j < l-o.orderItem.length(); j++) {cout<<" ";}
        cout << " | " << sum << endl;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printOrder(const vector<orderItemCount>& order) {
    size_t l = 0;
    for (const orderItemCount& o : order)
        if (o.orderItem.length() > l)
            l = o.orderItem.length();

    double total = 0;
    cout << fixed << setprecision(2);
    for (const orderItemCount& o : order){
        double sum = o.orderCount * o.orderPrice;
        total += sum;
        cout << setw(3)<<o.orderCount<<". | "<< o.orderItem;
        for (int j = 0; j < l-o.orderItem.length(); j++) {cout<<" ";}
        cout << " | " << sum << endl;
    }
    double subtotal = total / 1.21;
    double pvm = total - subtotal;
    cout << endl;
    cout << left << setw(l + 10) << "  Tarpine suma"    << right << subtotal << " EUR" << endl;
    cout << left << setw(l + 10) << "  Mokesciai (21%)" << right << pvm      << " EUR" << endl;
    cout << left << setw(l + 10) << "  Galutine suma"   << right << total    << " EUR" << endl;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printCheck (const vector<orderItemCount>& order){
size_t l = 0;
    for (const orderItemCount& type : order) {
        if (type.orderItem.length() > l)
            l = type.orderItem.length();
    }
ofstream fout("receipt.txt");
if (!fout.is_open()) {
cout << "Nepavyko atidaryti failo.\n";
perror("Reason");
return;
}

    double total = 0;
    fout << fixed << setprecision(2);
    for (const orderItemCount& o : order){
        double sum = o.orderCount * o.orderPrice;
        total += sum;
        fout << setw(3)<<o.orderCount<<". | "<< o.orderItem;
        for (int j = 0; j < l-o.orderItem.length(); j++) {fout<<" ";}
        fout << " | " << sum << endl;
    }
    double subtotal = total / 1.21;
    double pvm = total - subtotal;
    fout << endl;
    fout << left << setw(l + 10) << "  Tarpine suma"    << right << subtotal << " EUR" << endl;
    fout << left << setw(l + 10) << "  Mokesciai (21%)" << right << pvm      << " EUR" << endl;
    fout << left << setw(l + 10) << "  Galutine suma"   << right << total    << " EUR" << endl;

cout << "Failas issaugotas i receipt.txt\n";
}