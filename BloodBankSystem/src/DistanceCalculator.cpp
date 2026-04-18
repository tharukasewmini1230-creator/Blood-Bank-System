#include "../include/DistanceCalculator.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

const double DistanceCalculator::EARTH_RADIUS_KM = 6371.0;

double DistanceCalculator::toRadians(double degrees) {
    return degrees * (M_PI / 180.0);
}

double DistanceCalculator::calculateDistance(double lat1, double lon1,
                                             double lat2, double lon2) {
    double lat1Rad = toRadians(lat1);
    double lat2Rad = toRadians(lat2);
    double deltaLat = toRadians(lat2 - lat1);
    double deltaLon = toRadians(lon2 - lon1);

    double a =
        sin(deltaLat / 2) * sin(deltaLat / 2) +
        cos(lat1Rad) * cos(lat2Rad) *
        sin(deltaLon / 2) * sin(deltaLon / 2);

    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return EARTH_RADIUS_KM * c;
}

double DistanceCalculator::calculateDistance(const Donor& donor,
                                            double hospitalLat,
                                            double hospitalLon) {
    return calculateDistance(
        donor.getLatitude(),
        donor.getLongitude(),
        hospitalLat,
        hospitalLon
    );
}