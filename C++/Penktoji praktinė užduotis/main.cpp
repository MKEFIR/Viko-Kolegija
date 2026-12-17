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

void addItem(orderItemCount*& order, int& orderSize, const orderItemCount& item) {
    orderItemCount* bigger = new orderItemCount[orderSize + 1];
    for (int k = 0; k < orderSize; k++)
        bigger[k] = order[k];
    bigger[orderSize] = item;

    delete[] order;
    order = bigger;
    orderSize++;
}

void removeItem(orderItemCount*& order, int& orderSize, int pos) {
    orderItemCount* smaller = new orderItemCount[orderSize - 1];
    int j = 0;
    for (int k = 0; k < orderSize; k++)
        if (k != pos)
            smaller[j++] = order[k];

    delete[] order;
    order = smaller;
    orderSize--;
}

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
    getOrder(order, orderSize, menu, menuSize);
        clearScreen();
            printCheck(order, orderSize);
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
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getOrder(orderItemCount*& order, int& orderSize, const menuItemType* menu, int menuSize) {
    int choice, m, n;
    while (true) { again:
        showOrder(order, orderSize);
        cout<<endl;
        cout << "\n1 - Uzsakyti";
        cout << "\n2 - Pasalinti";
        cout << "\n0 - Baigti\n";
        cin >> m;
    if (m >= 0 && m <= 3) {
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
            for (int k = 0; k < orderSize; k++) {
                if (order[k].getName() == menu[choice - 1].getName()) {
                    order[k].addCount(n);
                    found = true;
                    break;
                }
            }
            if (!found)
                addItem(order, orderSize, orderItemCount(n, menu[choice - 1].getName(), menu[choice - 1].getPrice()));

        }
        if (m == 2) {
            if (orderSize > 0) {
                showOrder(order, orderSize);
                cout << "\n1 - "<<orderSize<<" pasalinti\n";
                cin >> choice;
                if (choice < 1 || choice > orderSize) {
                    cout << "Blogas pasirinkimas\n";
                    continue;
                }
                removeItem(order, orderSize, choice - 1);
            } else {cout<<"Uzsakymas yra tuscias\n";}
        } }else {goto again;}
        clearScreen();
        showMenu(menu, menuSize);
        cout<<endl;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void clearScreen() {
    cout << string(50, '\n');
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showOrder(const orderItemCount* order, int orderSize) {
size_t l = 0;
int i=0;
    for (int k = 0; k < orderSize; k++) {
        if (order[k].getName().length() > l)
            l = order[k].getName().length();
    }if (l<21) {l=21;}
    if (orderSize > 0) {
        cout<<" Nr.  Kiekis   Uzsakymas\n";
    }
    cout << fixed << setprecision(2);
    for (int k = 0; k < orderSize; k++) {
        cout << setw(3) << k + 1 << ". | " << setw(5)<<order[k].getCount()<< ". | "<< order[k].getName();
        for (int j = 0; j < l-order[k].getName().length(); j++) {cout<<" ";}
        cout << " | " << order[k].getSum() << endl;
    }

}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printCheck (const orderItemCount* order, int orderSize){
size_t l = 0;
int i=0;
    for (int k = 0; k < orderSize; k++) {
        if (order[k].getName().length() > l)
            l = order[k].getName().length();
    }if (l<21) {l=21;}
    if (orderSize > 0) {
        cout<<" Nr.  Kiekis   Uzsakymas\n";
    }
    cout << fixed << setprecision(2);
    for (int k = 0; k < orderSize; k++) {
        cout << setw(3) << k + 1 << ". | " << setw(5)<<order[k].getCount()<< ". | "<< order[k].getName();
        for (int j = 0; j < l-order[k].getName().length(); j++) {cout<<" ";}
        cout << " | " << order[k].getSum() << endl;
    }

    double total = 0;
    cout << fixed << setprecision(2);
    for (int k = 0; k < orderSize; k++) {
        total += order[k].getSum();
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

    if (orderSize > 0) {
        fout<<" Nr.  Kiekis   Uzsakymas\n";
    }
    fout << fixed << setprecision(2);
    for (int k = 0; k < orderSize; k++) {
        fout << setw(3) << k + 1 << ". | " << setw(5)<<order[k].getCount()<< ". | "<< order[k].getName();
        for (int j = 0; j < l-order[k].getName().length(); j++) {fout<<" ";}
        fout << " | " << order[k].getSum() << endl;
    }
    fout << endl;
    fout << left << setw(l + 10) << "  Tarpine suma"    << right << subtotal << " EUR" << endl;
    fout << left << setw(l + 10) << "  Mokesciai (21%)" << right << pvm      << " EUR" << endl;
    fout << left << setw(l + 10) << "  Galutine suma"   << right << total    << " EUR" << endl;

cout << "Failas issaugotas i receipt.txt\n";
}