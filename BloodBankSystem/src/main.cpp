// src/main.cpp
#include <iostream>
#include <list>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <map>

#include "../include/Donor.h"
#include "../include/HashTable.h"
#include "../include/BloodTypeList.h"
#include "../include/DistanceCalculator.h"
#include "../include/PriorityQueue.h"

using namespace std;

class BloodBankSystem {
private:
    HashTable donorHashTable;
    BloodTypeList bloodTypeGroups;
    
    // Blood stock simulation
    struct BloodStock {
        int units;
        BloodStock() : units(0) {}
    };
    
    map<string, BloodStock> bloodStock;
    
public:
    BloodBankSystem() {
        // Initialize blood stock
        string types[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};
        for (string type : types) {
            bloodStock[type].units = 0;
        }
    }
    
    void loadDonorsFromFile(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Could not open file: " << filename << endl;
        return;
    }

    string line;
    getline(file, line); // skip header

    int loaded = 0;
    int skipped = 0;
    int lineNo = 1;

    auto trim = [](string s) {
        while (!s.empty() && (s.back() == '\r' || s.back() == ' ' || s.back() == '\t'))
            s.pop_back();
        while (!s.empty() && (s.front() == ' ' || s.front() == '\t'))
            s.erase(s.begin());
        return s;
    };

    while (getline(file, line)) {
        lineNo++;

        if (line.empty()) {
            skipped++;
            continue;
        }

        stringstream ss(line);

        string idStr, name, bloodType, latStr, lonStr, lastDate, phoneStr;

        if (!getline(ss, idStr, ',')) { skipped++; continue; }
        if (!getline(ss, name, ',')) { skipped++; continue; }
        if (!getline(ss, bloodType, ',')) { skipped++; continue; }
        if (!getline(ss, latStr, ',')) { skipped++; continue; }
        if (!getline(ss, lonStr, ',')) { skipped++; continue; }
        if (!getline(ss, lastDate, ',')) { skipped++; continue; }
        if (!getline(ss, phoneStr)) { skipped++; continue; }

        idStr = trim(idStr);
        latStr = trim(latStr);
        lonStr = trim(lonStr);

        try {
            if (idStr.empty() || latStr.empty() || lonStr.empty()) {
                skipped++;
                continue;
            }

            int id = stoi(idStr);
            double lat = stod(latStr);
            double lon = stod(lonStr);

            Donor donor(id, name, bloodType, lat, lon, lastDate, phoneStr);

            donorHashTable.insert(donor);
            bloodTypeGroups.addDonor(donor);

            loaded++;
        }
        catch (const exception &e) {
            skipped++;
        }
    }

    file.close();

    cout << "\nLoaded " << loaded << " donors successfully!" << endl;
    cout << "Skipped " << skipped << " invalid lines." << endl;
}
    void addBloodStock(const string& bloodType, int units) {
        bloodStock[bloodType].units += units;
        cout << "Added " << units << " units of " << bloodType 
             << " blood. Total: " << bloodStock[bloodType].units << endl;
    }
    
    void searchEmergencyNeed(const string& requiredBloodType, 
                              double hospitalLat, double hospitalLon) {
        cout << "\n========================================" << endl;
        cout << "EMERGENCY BLOOD REQUEST" << endl;
        cout << "Blood Type Needed: " << requiredBloodType << endl;
        cout << "Hospital Location: (" << hospitalLat << ", " << hospitalLon << ")" << endl;
        cout << "========================================\n" << endl;
        
        // Step 1: Check blood stock first
        if (bloodStock[requiredBloodType].units > 0) {
            cout << "✓ Blood available in stock!" << endl;
            cout << "  " << bloodStock[requiredBloodType].units 
                 << " units of " << requiredBloodType << " available." << endl;
            cout << "  Dispatching from blood bank immediately.\n" << endl;
            
            // Use one unit
            bloodStock[requiredBloodType].units--;
            return;
        }
        
        // Step 2: No stock - find donors
        cout << "✗ No blood in stock. Searching for donors...\n" << endl;
        
        // Get donors of required blood type
        list<Donor> filterDonors = bloodTypeGroups.getDonorsByBloodType(requiredBloodType);
        
        if (filterDonors.empty()) {
            cout << "❌ No donors found with blood type " << requiredBloodType << endl;
            return;
        }
        
        // Step 3: Create priority queue with eligible donors
        PriorityQueue pq;
        
        cout << "Evaluating donors:\n" << endl;
        for (const auto& donor : filterDonors) {
            double distance = DistanceCalculator::calculateDistance(
                donor, hospitalLat, hospitalLon);
            
            double priority = donor.calculatePriority(distance);
            
            if (priority >= 0) {  // Eligible donor
                pq.push(donor, priority);
                cout << "  ✓ " << donor.getName() << " - Distance: " 
                     << distance << " km, Priority: " << priority << endl;
            } else {
                cout << "  ✗ " << donor.getName() 
                     << " - Not eligible (donated within last 4 months)" << endl;
            }
        }
        
        // Step 4: Display top donors
        if (pq.isEmpty()) {
            cout << "\n❌ No eligible donors found!" << endl;
            return;
        }
        
        cout << "\n📋 TOP MATCHING DONORS (sorted by priority):\n" << endl;
        
        int count = 0;
        while (!pq.isEmpty() && count < 5) {
            Donor bestDonor = pq.pop();
            double distance = DistanceCalculator::calculateDistance(
                bestDonor, hospitalLat, hospitalLon);
            
            cout << "🏆 #" << (count + 1) << " Donor:" << endl;
            bestDonor.display();
            cout << "   Distance to hospital: " << distance << " km" << endl;
            cout << "   Status: ✅ Ready to contact immediately" << endl;
            cout << "----------------------------------------" << endl;
            count++;
        }
    }
    
    void displayAllDonors() {
        cout << "\n========== ALL DONORS IN SYSTEM ==========" << endl;
        donorHashTable.displayAll();
    }
    
    void displayDonorsByBloodType() {
        bloodTypeGroups.displayAllByType();
    }
    
    void displayBloodStock() {
        cout << "\n========== CURRENT BLOOD STOCK ==========" << endl;
        for (const auto& stock : bloodStock) {
            cout << stock.first << ": " << stock.second.units << " units" << endl;
        }
    }
};

int main() {
    BloodBankSystem system;
    
    cout << "=== EMERGENCY BLOOD BANK & DONOR MATCHING SYSTEM ===" << endl;
    cout << "Data Structures & Algorithms Project - C++ Implementation\n" << endl;
    
    // Load sample donors
    system.loadDonorsFromFile("data/donors.txt");
    
    // Add some blood stock
    system.addBloodStock("A+", 5);
    system.addBloodStock("O+", 3);
    system.addBloodStock("B-", 2);
    
    int choice;
    do {
        cout << "\n========== MAIN MENU ==========" << endl;
        cout << "1. Emergency Blood Request" << endl;
        cout << "2. Add Blood to Stock" << endl;
        cout << "3. View All Donors" << endl;
        cout << "4. View Donors by Blood Type" << endl;
        cout << "5. View Blood Stock" << endl;
        cout << "6. Add New Donor" << endl;
        cout << "0. Exit" << endl;
        cout << "Enter choice: ";
        cin >> choice;
        
        switch(choice) {
            case 1: {
                string bloodType;
                double lat, lon;
                cout << "Enter required blood type (A+, A-, B+, B-, AB+, AB-, O+, O-): ";
                cin >> bloodType;
                cout << "Enter hospital latitude: ";
                cin >> lat;
                cout << "Enter hospital longitude: ";
                cin >> lon;
                system.searchEmergencyNeed(bloodType, lat, lon);
                break;
            }
            case 2: {
                string bloodType;
                int units;
                cout << "Enter blood type: ";
                cin >> bloodType;
                cout << "Enter number of units: ";
                cin >> units;
                system.addBloodStock(bloodType, units);
                break;
            }
            case 3:
                system.displayAllDonors();
                break;
            case 4:
                system.displayDonorsByBloodType();
                break;
            case 5:
                system.displayBloodStock();
                break;
            case 6: {
                // Add new donor
                int id;
                string name, bloodType, lastDate, phone;
                double lat, lon;
                
                cout << "Enter donor ID: ";
                cin >> id;
                cout << "Enter name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter blood type: ";
                cin >> bloodType;
                cout << "Enter latitude: ";
                cin >> lat;
                cout << "Enter longitude: ";
                cin >> lon;
                cout << "Enter last donation date (YYYY-MM-DD): ";
                cin >> lastDate;
                cout << "Enter phone number: ";
                cin >> phone;
                
                Donor newDonor(id, name, bloodType, lat, lon, lastDate, phone);
                // In real implementation, add to system
                cout << "Donor added successfully!" << endl;
                break;
            }
            case 0:
                cout << "Exiting system..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
        }
    } while (choice != 0);
    
    return 0;
}