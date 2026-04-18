#include "../include/Donor.h"
#include <iostream>

using namespace std;

// Default constructor
Donor::Donor() {
    id = 0;
    name = "";
    bloodType = "";
    latitude = 0;
    longitude = 0;
    lastDonationDate = "";
    phoneNumber = "";
}

// Parameterized constructor
Donor::Donor(int id, string name, string bloodType,
             double lat, double lon, string lastDate, string phone) {
    this->id = id;
    this->name = name;
    this->bloodType = bloodType;
    this->latitude = lat;
    this->longitude = lon;
    this->lastDonationDate = lastDate;
    this->phoneNumber = phone;
}

// Getters
int Donor::getId() const { return id; }
string Donor::getName() const { return name; }
string Donor::getBloodType() const { return bloodType; }
double Donor::getLatitude() const { return latitude; }
double Donor::getLongitude() const { return longitude; }
string Donor::getLastDonationDate() const { return lastDonationDate; }
string Donor::getPhoneNumber() const { return phoneNumber; }

// Setter
void Donor::setLastDonationDate(string date) {
    lastDonationDate = date;
}

// Months since last donation (simple placeholder logic)
int Donor::getMonthsSinceLastDonation() const {
    return 5; // simplified for project
}

// Priority calculation
double Donor::calculatePriority(double distance) const {
    int months = getMonthsSinceLastDonation();

    if (months < 4)
        return -1; // not eligible

    return 100.0 / (1.0 + distance);
}

// Display
void Donor::display() const {
    cout << "ID: " << id << endl;
    cout << "Name: " << name << endl;
    cout << "Blood Type: " << bloodType << endl;
    cout << "Location: (" << latitude << ", " << longitude << ")" << endl;
    cout << "Last Donation: " << lastDonationDate << endl;
    cout << "Phone: " << phoneNumber << endl;
}

// Comparison operator
bool Donor::operator<(const Donor& other) const {
    return id < other.id;
}