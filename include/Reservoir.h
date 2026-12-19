#ifndef RESERVOIR_H
#define RESERVOIR_H

#include <string>
using namespace std;

struct Reservoir {
    int id;
    string name;
    string basin;

    double totalCapacity;
    double floodLimitLevel;
    double normalLevel;
    double deadLevel;

    int buildYear;
};

#endif