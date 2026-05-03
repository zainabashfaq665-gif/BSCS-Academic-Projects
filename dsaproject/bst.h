#ifndef BST_H
#define BST_H

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>
#include <sstream>
#include<cstdlib>
#include <cstdio>

using namespace std;

enum FlightStatus { DEPARTED = 0, LANDED = 1, DELAYED = 2, SCHEDULED = 3 };

string StatusToString(FlightStatus s) {
    switch (s) {
        case DEPARTED: return "Departed";
        case LANDED:   return "Landed";
        case DELAYED:  return "Delayed";
        case SCHEDULED:return "Scheduled";
    }
    return "Unknown";
}

class ItemType {
private:
    string flightID;
    string destination;
    string departureTime;
    double durationHours;
    FlightStatus status;
    int delayMinutes;
public:
    ItemType() {
        flightID = "";
        destination = "";
        departureTime = "00:00";
        durationHours = 0.0;
        status = SCHEDULED;
        delayMinutes = 0;
    }
    void Initialize(const string& id, const string& dest, const string& dep,
                    double dur, FlightStatus st = SCHEDULED, int delay = 0) {
        flightID = id;
        destination = dest;
        departureTime = dep;
        durationHours = dur;
        status = st;
        delayMinutes = delay;
    }
    string GetFlightID() const { return flightID; }
    string GetDestination() const { return destination; }
    string GetDepartureTime() const { return departureTime; }
    double GetDuration() const { return durationHours; }
    FlightStatus GetStatus() const { return status; }
    int GetDelay() const { return delayMinutes; }

    // compare by FlightID (key)
    int ComparedTo(const ItemType& other) const {
        if (flightID < other.flightID) return -1;
        if (flightID > other.flightID) return 1;
        return 0;
    }

    string CalculateETA() const {
        int depHour = 0, depMin = 0;
        if (departureTime.size() >= 5) {
            depHour = (departureTime[0] - '0') * 10 + (departureTime[1] - '0');
            depMin  = (departureTime[3] - '0') * 10 + (departureTime[4] - '0');
        }
        int totalMin = depHour * 60 + depMin + (int)(durationHours * 60 + 0.5) + delayMinutes;
        totalMin %= (24 * 60);
        int arrH = totalMin / 60;
        int arrM = totalMin % 60;
        char buf[6];
        sprintf(buf, "%02d:%02d", arrH, arrM);
        return string(buf);
    }

    string Punctuality() const {
        if (delayMinutes > 0) return "Delayed";
        if (delayMinutes < 0) return "Early";
        return "On-Time";
    }

    void PrintSummary() const {
        cout << left << setw(8) << flightID << " | "
             << setw(12) << destination << " | "
             << setw(5) << departureTime << " | "
             << setw(4) << durationHours << " | "
             << setw(9) << StatusToString(status) << " | "
             << "Delay:" << setw(3) << delayMinutes << "m | "
             << "ETA:" << CalculateETA() << " | "
             << Punctuality() << "\n";
    }

    string ToLine() const {
        // FlightID,DepartureTime,Duration,Status,Delay,Destination
        char buf[512];
        sprintf(buf, "%s,%s,%.2f,%d,%d,%s",
                flightID.c_str(), departureTime.c_str(), durationHours, (int)status, delayMinutes, destination.c_str());
        return string(buf);
    }

    bool FromLine(const string& line) {
        // parse simple CSV with 6 fields
        string parts[6];
        int i = 0;
        string token;
        stringstream ss(line);
        while (i < 6 && getline(ss, token, ',')) {
            parts[i++] = token;
        }
        if (i < 6) return false;
        flightID = parts[0];
        departureTime = parts[1];
        durationHours = atof(parts[2].c_str());
        status = (FlightStatus)atoi(parts[3].c_str());
        delayMinutes = atoi(parts[4].c_str());
        destination = parts[5];
        return true;
    }
};

struct BSTNode {
    ItemType key;
    BSTNode* left;
    BSTNode* right;
    BSTNode(const ItemType& k) { key = k; left = NULL; right = NULL; }
};

class BST {
private:
    BSTNode* root;

    void inorderHelper(BSTNode* r) {
        if (!r) return;
        inorderHelper(r->left);
        r->key.PrintSummary();
        inorderHelper(r->right);
    }

    void deleteSubtree(BSTNode* r) {
        if (!r) return;
        deleteSubtree(r->left);
        deleteSubtree(r->right);
        delete r;
    }

    BSTNode* insertHelper(BSTNode* r, BSTNode* z) {
        if (!r) return z;
        int cmp = z->key.ComparedTo(r->key);
        if (cmp < 0) r->left = insertHelper(r->left, z);
        else r->right = insertHelper(r->right, z);
        return r;
    }

    BSTNode* searchHelper(BSTNode* r, const string& id) {
        if (!r) return NULL;
        ItemType tmp; tmp.Initialize(id, "", "00:00", 0.0);
        int cmp = tmp.ComparedTo(r->key);
        if (cmp == 0) return r;
        if (cmp < 0) return searchHelper(r->left, id);
        return searchHelper(r->right, id);
    }

    BSTNode* minimum(BSTNode* r) {
        if (!r) return NULL;
        while (r->left) r = r->left;
        return r;
    }

    BSTNode* deleteHelper(BSTNode* r, const string& id, bool& deleted) {
        if (!r) { deleted = false; return NULL; }
        ItemType tmp; tmp.Initialize(id, "", "00:00", 0.0);
        int cmp = tmp.ComparedTo(r->key);
        if (cmp < 0) r->left = deleteHelper(r->left, id, deleted);
        else if (cmp > 0) r->right = deleteHelper(r->right, id, deleted);
        else {
            deleted = true;
            if (!r->left) {
                BSTNode* t = r->right;
                delete r;
                return t;
            } else if (!r->right) {
                BSTNode* t = r->left;
                delete r;
                return t;
            } else {
                BSTNode* y = minimum(r->right);
                r->key = y->key;
                r->right = deleteHelper(r->right, y->key.GetFlightID(), deleted);
            }
        }
        return r;
    }

    int countFlights(BSTNode* r) {
        if (!r) return 0;
        return 1 + countFlights(r->left) + countFlights(r->right);
    }

    int countOnTime(BSTNode* r) {
        if (!r) return 0;
        int c = countOnTime(r->left) + countOnTime(r->right);
        if (r->key.GetDelay() == 0) c++;
        return c;
    }

    void SaveHelper(BSTNode* r, ofstream& fout) {
        if (!r) return;
        SaveHelper(r->left, fout);
        fout << r->key.ToLine() << "\n";
        SaveHelper(r->right, fout);
    }

   
    void printTreeHelper(BSTNode* node, int space) {
        if (!node) return;

        space += 10;

        printTreeHelper(node->right, space);

        cout << "\n";
        for (int i = 10; i < space; i++)
            cout << " ";
        cout << node->key.GetFlightID() << "\n";

        printTreeHelper(node->left, space);
    }

public:
    BST() { root = NULL; }
    ~BST() { deleteSubtree(root); }

    void Insert(const ItemType& it) {
        BSTNode* z = new BSTNode(it);
        root = insertHelper(root, z);
    }

    BSTNode* Search(const string& id) { return searchHelper(root, id); }

    bool DeleteByID(const string& id) {
        bool del = false;
        root = deleteHelper(root, id, del);
        return del;
    }

    void DisplayAll() {
        if (!root) { cout << "No flights available.\n"; return; }
        cout << left << setw(8) << "Flight" << " | " << setw(12) << "Destination" << " | "
             << setw(5) << "Dep" << " | " << setw(4) << "Dur" << " | " << setw(9) << "Status"
             << " | Delay | ETA | Punctuality\n";
        inorderHelper(root);
    }

  
    void PrintTree() {
        cout << "\n------ BST Tree (Top-Down Rotated) ------\n";
        printTreeHelper(root, 0);
        cout << "------------------------------------------\n";
    }

    int TotalFlights() { return countFlights(root); }
    int OnTimeCount() { return countOnTime(root); }

    bool LoadFromFile(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) return false;
        string line;
        while (getline(fin, line)) {
            if (line.size() == 0) continue;
            ItemType it;
            if (it.FromLine(line)) Insert(it);
        }
        fin.close();
        return true;
    }

    bool SaveToFile(const string& filename) {
        ofstream fout(filename.c_str());
        if (!fout) return false;
        SaveHelper(root, fout);
        fout.close();
        return true;
    }
};

#endif
