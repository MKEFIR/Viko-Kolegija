#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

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
void showOrder(const vector<orderItemCount>& order);
void printCheck (const vector<orderItemCount>& order);


int main() {
    int meniu; int i=0;
    vector<menuItemType> menu;
    vector<orderItemCount> order;

    getData(menu);

    cout<<"---------------Sveiki atvyko i Restorano---------------\n";
    again:
    showMenu(menu);
    cout<<endl;
    getOrder(order, menu);
        cout <<"Ar notite dar uzsakity pas mus?"<< endl;
        cout <<"1 - Taip\n0 - Ne"<< endl;
        cin >> meniu;
        if (meniu == 1) {
            goto again;
        } else if (meniu == 0) {
            showOrder(order);
            printCheck(order);
        }else {
            cout <<"Blogia komanda"<<endl;
        }

cout <<"\n  Aciu kad naudojates musu paslaugus"<<endl; return 1;

return 0;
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
                order.erase(order.begin() + choice -1);
                cout<<"\nPasalintas\n";
            }else {cout<<"Uzsakymas yra tuscias\n";}
        }
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showOrder(const vector<orderItemCount>& order) {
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
    double pvm=total*0.21, subtotal=total*0.79;
    cout<<endl;
    cout << "  Tarpine suma ";
    for (int j = 0; j < l-14; j++) {cout<<" ";}
    cout << subtotal << " EUR" << endl;
    cout << "  Mokesciai (21%) ";
    for (int j = 0; j < l-17; j++) {cout<<" ";}
    cout << pvm<< " EUR" << endl;
    cout << "  Galutine suma ";
    for (int j = 0; j < l-15; j++) {cout<<" ";}
    cout<< total<< " EUR" << endl;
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
    cout << fixed << setprecision(2);
    for (const orderItemCount& o : order){
        double sum = o.orderCount * o.orderPrice;
        total += sum;
        fout << setw(3)<<o.orderCount<<". | "<< o.orderItem;
        for (int j = 0; j < l-o.orderItem.length(); j++) {fout<<" ";}
        fout << " | " << sum << endl;
    }
    double pvm=total*0.21, subtotal=total*0.79;
    fout<<endl;
    fout << "  Tarpine suma ";
    for (int j = 0; j < l-14; j++) {fout<<" ";}
    fout << subtotal << " EUR" << endl;
    fout << "  Mokesciai (21%) ";
    for (int j = 0; j < l-17; j++) {fout<<" ";}
    fout << pvm<< " EUR" << endl;
    fout << "  Galutine suma ";
    for (int j = 0; j < l-15; j++) {fout<<" ";}
    fout<< total<< " EUR" << endl;

cout << "Failas issaugotas i receipt.txt\n";
}