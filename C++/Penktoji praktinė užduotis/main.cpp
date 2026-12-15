#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <cstdlib>

using namespace std;

class menuItemType {
private:
    string menuItem;
    double menuPrice;
public:
    menuItemType() : menuItem(""), menuPrice(0) {}
    menuItemType(const string& name, double price) : menuItem(name), menuPrice(price) {}
    string getName() const { return menuItem; }
    double getPrice() const { return menuPrice; }
};

class orderItemCount {
private:
    int orderCount;
    string orderItem;
    double orderPrice;
public:
    orderItemCount() : orderCount(0), orderItem(""), orderPrice(0) {}
    orderItemCount(int count, const string& item, double price)
        : orderCount(count), orderItem(item), orderPrice(price) {}
    string getName() const { return orderItem; }
    int getCount() const { return orderCount; }
    void addCount(int n) { orderCount += n; }
    double getSum() const { return orderCount * orderPrice; }
};

void getData(menuItemType*& menu, int& menuSize);
void showMenu(const menuItemType* menu, int menuSize);
void getOrder(orderItemCount*& order, int& orderSize, const menuItemType* menu, int menuSize);
void clearScreen();
void showOrder(const orderItemCount* order, int orderSize);
void printCheck (const orderItemCount* order, int orderSize);

int main() {
    int meniu; int i=0;
    menuItemType* menu = nullptr;
    int menuSize = 0;
    orderItemCount* order = nullptr;
    int orderSize = 0;

    getData(menu, menuSize);
    ifstream file("meniu.txt");
            if (!file.is_open()) {
                return 0;
            }
    cout<<"---------------Sveiki atvyko i Restorano---------------\n";
    showMenu(menu, menuSize);
    cout<<endl;
   // getOrder(order, orderSize, menu, menuSize);
  //      clearScreen();
   //         printCheck(order, orderSize);
cout <<"\n  Aciu kad naudojates musu paslaugus"<<endl;
    delete[] menu;
    delete[] order;
    return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getData(menuItemType*& menu, int& menuSize) {
    ifstream fin("meniu.txt");
    if (!fin.is_open()) {
        cout << "Nepavyko atidaryti failo.\n";
        return;
    }

    string name;
    double price;
    int count = 0;
    while (getline(fin, name, ',') && fin >> price) {
        fin >> ws;
        count++;
    }

    menu = new menuItemType[count];
    menuSize = 0;

    fin.clear();
    fin.seekg(0);

    while (getline(fin, name, ',') && fin >> price) {
        fin >> ws;
        menu[menuSize++] = menuItemType(name, price);
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showMenu(const menuItemType* menu, int menuSize) {
size_t l = 0;
int i=0;
    for (int k = 0; k < menuSize; k++) {
        if (menu[k].getName().length() > l)
            l = menu[k].getName().length();
    }
    if (l<21) {l=21;}
    cout << fixed << setprecision(2);
    cout <<" Nr.  Patiekalo pavadinimas";
    for (int j = 0; j < l-21; j++) {cout<<" ";}
    cout <<"  Kaina (EUR)\n";
    for (int k = 0; k < menuSize; k++) {
        cout << setw(3) << k + 1 << ". | " << menu[k].getName();
         for (int j = 0; j < l-menu[k].getName().length(); j++) {cout<<" ";}
        cout<< " | " << menu[k].getPrice() << endl;
    }
}/*
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getOrder(orderItemCount*& order, int& orderSize, const menuItemType* menu, int menuSize) {
    int choice, m, n;
    while (true) {
        showOrder(order, orderSize);
        cout<<endl;
        cout << "\n1 - Uzsakyti";
        cout << "\n2 - Pasalinti";
        cout << "\n0 - Baigti\n";
        cin >> m;
        if (m == 0) break;
        if (m == 1) {
            cout << "\n1 - "<<menuSize<<" uzsakyti\n";
            cin >> choice;
            if (choice < 1 || choice > menuSize) {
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
}*/
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showOrder(const orderItemCount* order, int orderSize) {
size_t l = 0;
int i=0;
    for (int k = 0; k < orderSize; k++) {
        if (order[k].getName().length() > l)
            l = order[k].getName().length();
    }
    if (!order.empty()) {
        cout<<" Nr. | Kiekis | Uzsakymas\n";
    }
    double total = 0;
    cout << fixed << setprecision(2);
    for (int k = 0; k < orderSize; k++) {
        double sum = o.orderCount * o.orderPrice;
        total += sum;
        cout << setw(3) << k + 1 << ". | " << order[k].getName() << order[k].getName();
        for (int j = 0; j < l-order[k].getName().length(); j++) {cout<<" ";}
        cout << " | " << order[k].getSum() << endl;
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
}/*
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printCheck (const orderItemCount* order, int orderSize){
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
}*/