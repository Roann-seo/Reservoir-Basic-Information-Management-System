#ifndef RESERVOIR_LIST_H
#define RESERVOIR_LIST_H

#include "Reservoir.h"

class ReservoirList {
private:
    Reservoir* data;
    int length;
    int capacity;

    void expand();

public:
    ReservoirList(int initialCapacity = 100);
    ~ReservoirList();

    ReservoirList(const ReservoirList&) = delete;
    ReservoirList& operator=(const ReservoirList&) = delete;

    int size() const;

    bool add(const Reservoir& r);
    bool remove(int id);
    bool update(int id, const Reservoir& r);

    Reservoir* findById(int id);
    const Reservoir* findById(int id) const;

    const Reservoir& at(int index) const;
    Reservoir& at(int index);

    void clear();
};

#endif