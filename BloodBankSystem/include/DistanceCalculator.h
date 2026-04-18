// include/DistanceCalculator.h
#ifndef DISTANCECALCULATOR_H
#define DISTANCECALCULATOR_H

#include "Donor.h"
#include <cmath>
#include <iostream>

using namespace std;

class DistanceCalculator {
private:
    static const double EARTH_RADIUS_KM;
    
    static double toRadians(double degrees);
    
public:
    // Haversine formula to calculate distance between two points
    static double calculateDistance(double lat1, double lon1, 
                                     double lat2, double lon2);
    
    static double calculateDistance(const Donor& donor, 
                                     double hospitalLat, double hospitalLon);
};
#endif