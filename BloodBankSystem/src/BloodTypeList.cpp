#include "../include/BloodTypeList.h"
#include <iostream>

BloodTypeList::BloodTypeList() {
    bloodTypeGroups.resize(8);
}

int BloodTypeList::getBloodTypeIndex(const string& bloodType) const {
    if (bloodType == "A+") return 0;
    if (bloodType == "A-") return 1;
    if (bloodType == "B+") return 2;
    if (bloodType == "B-") return 3;
    if (bloodType == "AB+") return 4;
    if (bloodType == "AB-") return 5;
    if (bloodType == "O+") return 6;
    if (bloodType == "O-") return 7;
    return -1;
}

void BloodTypeList::addDonor(const Donor& donor) {
    int index = getBloodTypeIndex(donor.getBloodType());
    if (index != -1) {
        bloodTypeGroups[index].push_back(donor);
    }
}

list<Donor> BloodTypeList::getDonorsByBloodType(const string& bloodType) const {
    int index = getBloodTypeIndex(bloodType);
    if (index == -1) return {};
    return bloodTypeGroups[index];
}

void BloodTypeList::removeDonor(int donorId, const string& bloodType) {
    int index = getBloodTypeIndex(bloodType);
    if (index == -1) return;

    for (auto it = bloodTypeGroups[index].begin();
         it != bloodTypeGroups[index].end(); ++it) {
        if (it->getId() == donorId) {
            bloodTypeGroups[index].erase(it);
            return;
        }
    }
}

void BloodTypeList::displayAllByType() const {
    string types[] = {"A+", "A-", "B+", "B-", "AB+", "AB-", "O+", "O-"};

    for (int i = 0; i < 8; i++) {
        cout << "\n===== Blood Type: " << types[i] << " =====\n";

        if (bloodTypeGroups[i].empty()) {
            cout << "No donors available\n";
        } else {
            for (const auto& donor : bloodTypeGroups[i]) {
                donor.display();
                cout << "-------------------\n";
            }
        }
    }
}