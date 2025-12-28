//Komplike bir kod olmadigi icin kod aciklamasi yazma gereksiniminde bulunmadim.
#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;

string plates[20];
long long entryTimes[20];
int carCount = 0;
const double PRICE_PER_HOUR = 50.0;

long long now() {
    return time(NULL);
}

void save() {
    ofstream file("parking_database.txt");
    file << carCount << endl;
    for (int i = 0; i < carCount; i++)
        file << plates[i] << " " << entryTimes[i] << endl;
    file.close();
}

void load() {
    ifstream file("parking_database.txt");
    if (!file) return;
    file >> carCount;
    for (int i = 0; i < carCount; i++)
        file >> plates[i] >> entryTimes[i];
    file.close();
}

void status() {
    double rate = (carCount / 20.0) * 100;

    cout << "\nISPARK Capacity: 20"
         << "\nOccupied: " << carCount
         << "\nISPARK Available: " << 20 - carCount
         << "\nOccupancy: %" << rate << endl;

    if (carCount >= 16)
        cout << "ALERT : HIGH TRAFFIC (80%+)\n";
}

void addCar() {
    if (carCount >= 20) {
        cout << "ISPARK FULL!\n";
        return;
    }

    string newPlate;
    cout << "Plate: ";
    cin >> newPlate;

    for (int i = 0; i < carCount; i++) {
        if (plates[i] == newPlate) {
            cout << "This plate is already inside!\n";
            return;
        }
    }

    plates[carCount] = newPlate;
    entryTimes[carCount] = now();
    carCount++;
    save();
}

void removeCar() {
    cout << "Plate to remove: ";
    string p; cin >> p;

    for (int i = 0; i < carCount; i++) {
        if (plates[i] == p) {
            long long diff = now() - entryTimes[i];
            double hours = diff / 3600.0;
            if (hours < 1) hours = 1;

            double fee = hours * PRICE_PER_HOUR;
            if (fee < 50) fee = 50;

            cout << "Fee: " << fee << " TL\n";

            for (int j = i; j < carCount - 1; j++) {
                plates[j] = plates[j + 1];
                entryTimes[j] = entryTimes[j + 1];
            }
            carCount--;
            save();
            return;
        }
    }
    cout << "Not found!\n";
}

int main() {
    load();
    int choice;
    while (true) {
        cout << "\n1) Status\n2) Add Car\n3) Remove Car\n0) Exit\nChoice : ";
        cin >> choice;

        if (choice == 0) {
            save();
            cout << "System data saved.\n";
            break;
        }
        else if (choice == 1) status();
        else if (choice == 2) addCar();
        else if (choice == 3) removeCar();
    }
    cout << "Goodbye!\n";
}
