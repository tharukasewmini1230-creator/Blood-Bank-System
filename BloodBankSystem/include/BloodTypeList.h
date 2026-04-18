#ifndef BLOODTYPELIST_H
#define BLOODTYPELIST_H

#include "Donor.h"
#include <list>
#include <string>
#include <vector>

using namespace std;

class BloodTypeList {
private:
    vector<list<Donor>> bloodTypeGroups;

    int getBloodTypeIndex(const string& bloodType) const;

public:
    BloodTypeList();

    void addDonor(const Donor& donor);
    list<Donor> getDonorsByBloodType(const string& bloodType) const;
    void removeDonor(int donorId, const string& bloodType);
    void displayAllByType() const;
};

#endif