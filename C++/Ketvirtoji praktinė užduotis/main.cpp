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
void getOrder(const vector<menuItemType>& menu, vector<orderItemCount>& order);
void showOrder(const vector<orderItemCount>& order);
void printCheck (const vector<orderItemCount>& order);


int main() {
    int meniu; int i=0;
    vector<menuItemType> menu;
    vector<orderItemCount> order;
    menuItemType type;
    menuItemType count;

    getData(menu);
    back:
    cout <<"Ar notite uzsakyti pas mus?"<< endl;
    cout <<"1 - Taip\n0 - Ne"<< endl;
    cin >> meniu;

    if (meniu == 1) {

        showMenu(menu);


        again:
        getOrder(menu, order);
        cout <<"Ar notite dar uzsakity pas mus?"<< endl;
        cout <<"1 - Taip\n0 - Ne"<< endl;
        cin >> meniu;
        if (meniu == 1) {goto again;}
        showOrder(order);
    }else if (meniu == 0) {
        cout <<"Aciu kad naudojates musu paslaugus"<< endl;
        return 1;
    } else {
     cout <<"Tokios komandos nera"<< endl;
        goto back;
    }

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

    cout << fixed << setprecision(2);
    for (const menuItemType& type : menu){
        if (i<9) {cout<<"  ";}
        else if (i<99) {cout<<" ";}
        cout <<++i<<". | "<< type.menuItem;
        for (int j = 0; j < l-type.menuItem.length(); j++) {cout<<" ";}
        cout << " | " << type.menuPrice << endl;
    }
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getOrder(const vector<menuItemType>& menu, vector<orderItemCount>& order) {
int n, m;
    cout<<"Pasirinkite pozicija"<<endl;
    cin >> n;
    m=
    order.push_back(10);
    menuItemType selected = menu[n - 1];
    cout << selected.menuItem << " " << selected.menuPrice << endl;

    if (!order.empty()) {
        order.pop_back();
    }
return;
}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void showOrder(const vector<orderItemCount>& order) {
    size_t l = 0;
    int i=0;

    for (const orderItemCount& count : order) {
        if (count.orderItem.length() > l)
            l = count.orderItem.length();
    }

    cout << fixed << setprecision(2);
    for (const orderItemCount& count : order){
        if (i<9) {cout<<"  ";}
        else if (i<99) {cout<<" ";}
        cout <<++i<<". | "<< count.orderItem;
        for (int j = 0; j < l-count.orderItem.length(); j++) {cout<<" ";}
        cout << " | " << count.orderPrice << endl;
    }



}
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void printCheck (){
            ofstream fout("receipt.txt");
            if (!fout.is_open()) {
                cout << "Nepavyko atidaryti failo.\n";
                perror("Reason");
                return;
            }









        cout << "Failas issaugotas i receipt.txt\n";
        cout<<"Aciu kad naudojades musu pauslaugos";
}