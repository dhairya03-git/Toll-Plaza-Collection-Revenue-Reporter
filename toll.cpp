
#include <iostream>
#include <fstream>
using namespace std;

struct Vehicle {
    string number, type;
    int lane;
    double toll;
};

class TollPlaza {
    Vehicle v[100];
    int count = 0;

public:
    static int total;

    void addVehicle() {
        if (count == 100) return;

        cout << "Vehicle Number: ";
        cin >> v[count].number;

        cout << "Type (Car/Bike/Bus/Truck): ";
        cin >> v[count].type;

        cout << "Lane (1-3): ";
        cin >> v[count].lane;

        if (v[count].lane < 1 || v[count].lane > 3) {
            cout << "Invalid Lane!\n";
            return;
        }

        if (v[count].type == "Car") v[count].toll = 100;
        else if (v[count].type == "Bike") v[count].toll = 50;
        else if (v[count].type == "Bus") v[count].toll = 200;
        else if (v[count].type == "Truck") v[count].toll = 300;
        else {
            cout << "Invalid Type!\n";
            return;
        }

        int r;
        cout << "Return Journey (1=Yes, 0=No): ";
        cin >> r;

        if (r == 1) v[count].toll /= 2;

        cout << "Toll: Rs. " << v[count].toll << endl;

        count++;
        total++;
    }

    void report(int lane = 0) {
        double sum = 0;

        for (int i = 0; i < count; i++) {
            if (lane == 0 || v[i].lane == lane) {
                cout << v[i].number << " "
                     << v[i].type << " Rs. "
                     << v[i].toll << endl;
                sum += v[i].toll;
            }
        }

        cout << "Total Collection: Rs. " << sum << endl;
    }

    void saveFile() {
        ofstream f("report.txt");
        for (int i = 0; i < count; i++)
            f << v[i].number << " " << v[i].type
              << " " << v[i].toll << endl;

        f << "Total Vehicles: " << count;
        f.close();
        cout << "Report Saved!\n";
    }
};

int TollPlaza::total = 0;

int main() {
    TollPlaza p;
    int ch, lane;

    do {
        cout << "\n1.Add Vehicle\n2.All Report\n";
        cout << "3.Lane Report\n4.Total Vehicles\n";
        cout << "5.Save Report\n0.Exit\n";
        cout << "Choice: ";
        cin >> ch;

        switch (ch) {
            case 1: p.addVehicle(); break;
            case 2: p.report(); break;
            case 3:
                cout << "Enter Lane: ";
                cin >> lane;
                if (lane >= 1 && lane <= 3)
                    p.report(lane);
                else
                    cout << "Invalid Lane!\n";
                break;
            case 4: cout << "Total Vehicles: " << TollPlaza::total << endl; break;
            case 5: p.saveFile(); break;
            case 0: p.saveFile(); cout << "Exit!\n"; break;
            default: cout << "Invalid Choice!\n";
        }
    } while (ch != 0);

    return 0;
}
