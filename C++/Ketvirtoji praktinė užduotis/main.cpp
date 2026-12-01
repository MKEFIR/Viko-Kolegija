#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;
const int max_ilosc=100;

struct menuItemType {
    string menuItem;
    double menuPrice;
};

void getData(vector<menuItemType>& menu);
void showMenu(const vector<menuItemType>& menu);
void printCheck ();


int main() {
    vector<menuItemType> menu;
    menuItemType type;

    getData(menu);
    showMenu(menu);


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


    cout << fixed << setprecision(2);
    for (const menuItemType& type : menu)
        cout << type.menuItem << " " << type.menuPrice << endl;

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