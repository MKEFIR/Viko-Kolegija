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

void getData ();
void showMenu ();
void printCheck ();


int main() {
    int cont=0;
    menuItemType uzs[max_ilosc];
    vector<int> menuList;

getData();

do {


}while (cont!=0);
    
    printCheck();
return 0;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void getData () {
        ifstream fin("meniu.txt");
        if (!fin.is_open()) {
            cout << "Nepavyko atidaryti failo.\n";
            perror("Reason");
            return;
        }
    cout<<"Meniu";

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