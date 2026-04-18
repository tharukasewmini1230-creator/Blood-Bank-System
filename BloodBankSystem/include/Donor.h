// include/Donor.h
#ifndef DONOR_H
#define DONOR_H

#include <string>
#include <iostream>

class Donor {
private:
    int id;
    std::string name;
    std::string bloodType;      // A+, A-, B+, B-, AB+, AB-, O+, O-
    double latitude;           
    double longitude;          
    std::string lastDonationDate;  // YYYY-MM-DD format
    std::string phoneNumber;

public:
    // Constructors
    Donor();
    Donor(int id, std::string name, std::string bloodType, 
          double lat, double lon, std::string lastDate, std::string phone);

    // Getters
    int getId() const;
    std::string getName() const;
    std::string getBloodType() const;
    double getLatitude() const;
    double getLongitude() const;
    std::string getLastDonationDate() const;
    std::string getPhoneNumber() const;

    // Setters
    void setLastDonationDate(std::string date);

    // Helper methods
    int getMonthsSinceLastDonation() const;
    double calculatePriority(double distance) const;

    // Display
    void display() const;

    // Comparison operator for Priority Queue
    bool operator<(const Donor& other) const;
};

#endif