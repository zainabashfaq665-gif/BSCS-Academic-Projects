
#include <iostream>
#include <string>
#include <limits>
#include <cctype>
#include <ctime>
#include <fstream>
#include "bst.h"
#include "avl.h"
#include "bfs.h"

using namespace std;

const string FLIGHTS_FILE = "flights.txt";
const string AIRPORTS_FILE = "airports.txt";
const string ROUTES_FILE = "routes.txt";

// ///////// Utility / IO helpers 

void pauseConsole() {
    cout << "\nPress Enter to continue...";
    string tmp;
    getline(cin, tmp);
}

int ReadInt(const string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX) {
    int value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (value < minVal || value > maxVal) {
            cout << "Invalid range. Enter a number";
            if (minVal != INT_MIN) cout << " >= " << minVal;
            if (maxVal != INT_MAX) cout << " and <= " << maxVal;
            cout << ".\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        return value;
    }
}

double ReadDouble(const string& prompt, double minVal = -1e9, double maxVal = 1e9) {
    double value;
    while (true) {
        cout << prompt;
        if (!(cin >> value)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        if (value < minVal || value > maxVal) {
            cout << "Invalid range. Enter a number";
            if (minVal != -1e9) cout << " >= " << minVal;
            if (maxVal != 1e9) cout << " and <= " << maxVal;
            cout << ".\n";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return value;
    }
}

////////////////// Flight input 

ItemType ReadFlightFromUser() {
    string id, dest, dep;
    while (true) {
        cout << "Enter Flight ID: ";
        getline(cin, id);
        if (!id.empty()) break;
        cout << "Flight ID cannot be empty.\n";
    }
    while (true) {
        cout << "Enter Destination: ";
        getline(cin, dest);
        if (!dest.empty()) break;
        cout << "Destination cannot be empty.\n";
    }
    while (true) {
        cout << "Enter Departure Time (HH:MM): ";
        getline(cin, dep);
        if (dep.size() == 5 && dep[2] == ':' &&
            isdigit(dep[0]) && isdigit(dep[1]) &&
            isdigit(dep[3]) && isdigit(dep[4])) break;
        cout << "Invalid format. Please use HH:MM.\n";
    }

    double dur = ReadDouble("Enter Duration in hours: ", 0.0);
    int st = ReadInt("Enter Status (0=Departed,1=Landed,2=Delayed,3=Scheduled): ", 0, 3);
    int delay = ReadInt("Enter Delay Minutes: ", 0);

    ItemType it;
    it.Initialize(id, dest, dep, dur, (FlightStatus)st, delay);
    return it;
}

////////////////// Search time comparison 

void CompareSearchTimes(BST& bst, AVL& avl) {
    string id;
    cout << "Enter Flight ID to compare search time: ";
    getline(cin, id);
    if (id.empty()) {
        cout << "Flight ID cannot be empty.\n";
        return;
    }

    const int repetitions = 15000;
    clock_t s, e;

    s = clock();
    for (int i = 0; i < repetitions; ++i) bst.Search(id);
    e = clock();
    double bstAvgMs = double(e - s) * 1000.0 / CLOCKS_PER_SEC / repetitions;

    s = clock();
    for (int i = 0; i < repetitions; ++i) avl.Search(id);
    e = clock();
    double avlAvgMs = double(e - s) * 1000.0 / CLOCKS_PER_SEC / repetitions;

    cout << "Average Search Time over " << repetitions << " runs:\n";
    cout << "BST: " << bstAvgMs << " ms\n";
    cout << "AVL: " << avlAvgMs << " ms\n";
}



void CreateSampleFilesIfMissing() {
    ifstream fin(FLIGHTS_FILE.c_str());
    if (!fin) {
        ofstream fout(FLIGHTS_FILE.c_str());
        fout << "PK101,09:00,2.00,3,0,Karachi\n";
        fout << "PK102,12:00,3.00,2,30,Lahore\n";
        fout << "PK103,06:30,1.50,3,0,Islamabad\n";
        fout << "PK104,15:45,2.25,3,0,Skardu\n";
        fout.close();
    } else fin.close();

    fin.clear();
    fin.open(AIRPORTS_FILE.c_str());
    if (!fin) {
        ofstream fout(AIRPORTS_FILE.c_str());
        fout << "0,KHI,Karachi International,Karachi,Pakistan,1\n";
        fout << "1,LHE,Lahore International,Lahore,Pakistan,1\n";
        fout << "2,ISB,Islamabad International,Islamabad,Pakistan,1\n";
        fout << "3,SKD,Skardu,Skardu,Pakistan,0\n";
        fout.close();
    } else fin.close();

    fin.clear();
    fin.open(ROUTES_FILE.c_str());
    if (!fin) {
        ofstream fout(ROUTES_FILE.c_str());
        fout << "0,1\n1,2\n2,3\n0,2\n1,3\n";
        fout.close();
    }
    else fin.close();
}

///////////////// Main 

int main() {
    CreateSampleFilesIfMissing();

    BST bst;
    AVL avl;
    Graph g;

    bst.LoadFromFile(FLIGHTS_FILE);
    avl.LoadFromFile(FLIGHTS_FILE);
    g.LoadAirports(AIRPORTS_FILE);
    g.LoadRoutes(ROUTES_FILE);

    while (true) {
        cout << "\n---------------\n";
        cout << "FLIGHT MENU\n";
        cout << "---------------\n";
        cout << "1. Add Flight\n";
        cout << "2. Search Flight\n";
        cout << "3. Delete Flight\n";
        cout << "4. Display Flights (BST)\n";
        cout << "5. Display Flights (AVL)\n";
        cout << "6. Print BST Tree Structure\n";
        cout << "7. Print AVL Tree Structure\n";
        cout << "8. Plan Trip (BFS)\n";
        cout << "9. Compare Search Time (BST vs AVL)\n";
        cout << "10. Exit\n";

        int choice = ReadInt("Enter choice: ", 1, 10);

        if (choice == 1) {
            ItemType it = ReadFlightFromUser();
            bst.Insert(it);
            avl.Insert(it);
            bst.SaveToFile(FLIGHTS_FILE);
            avl.SaveToFile(FLIGHTS_FILE);
            cout << "\nFlight Added.\n";
            pauseConsole();
        }
        else if (choice == 2) {
            string id;
            cout << "Enter Flight ID: ";
            getline(cin, id);

            BSTNode* bRes = bst.Search(id);
            AVLNode* aRes = avl.Search(id);

            if (bRes) { cout << "\nBST Result:\n"; bRes->key.PrintSummary(); }
            else cout << "Not found in BST.\n";

            if (aRes) { cout << "\nAVL Result:\n"; aRes->key.PrintSummary(); }
            else cout << "Not found in AVL.\n";

            pauseConsole();
        }
        else if (choice == 3) {
            string id;
            cout << "Enter Flight ID to delete: ";
            getline(cin, id);

            bool bDel = bst.DeleteByID(id);
            bool aDel = avl.DeleteByID(id);

            if (!bst.SaveToFile(FLIGHTS_FILE)) cout << "Warning: unable to save BST.\n";
            if (!avl.SaveToFile(FLIGHTS_FILE)) cout << "Warning: unable to save AVL.\n";

            if (bDel || aDel) cout << "Flight deleted.\n";
            else cout << "Flight not found.\n";

            pauseConsole();
        }
        else if (choice == 4) {
            cout << "\nBST Flight List:\n";
            bst.DisplayAll();
            pauseConsole();
        }
        else if (choice == 5) {
            cout << "\nAVL Flight List:\n";
            avl.DisplayInorder();
            cout << "Rotations: " << avl.RotationCount() << "\n";
            pauseConsole();
        }
        else if (choice == 6) {
            cout << "\nBST Tree Structure:\n";
            bst.PrintTree();
            pauseConsole();
        }
        else if (choice == 7) {
            cout << "\nAVL Tree Structure:\n";
            avl.PrintTree();
            pauseConsole();
        }

       
        else if (choice == 8) {

            
            int src = ReadInt("Enter Source Airport ID: ", 0);
            int dst = ReadInt("Enter Destination Airport ID: ", 0);

            g.BFS(src, dst);
            pauseConsole();
        }
       

        else if (choice == 9) {
            CompareSearchTimes(bst, avl);
            pauseConsole();
        }
        else if (choice == 10) {
            bst.SaveToFile(FLIGHTS_FILE);
            avl.SaveToFile(FLIGHTS_FILE);
            cout << "Goodbye!\n";
            break;
        }
    }

    return 0;
}

