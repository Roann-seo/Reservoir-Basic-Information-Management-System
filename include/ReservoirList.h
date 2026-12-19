#ifndef RESERVOIRLIST_H
#define RESERVOIRLIST_H

#include "Reservoir.h"

class ReservoirList {
private:
    struct Node {
        Reservoir data;
        Node* next;

        Node(const Reservoir& r)
            : data(r), next(nullptr) {}
    };

    Node* head;

public:
    ReservoirList();
    ~ReservoirList();

    void add(const Reservoir& r);
    bool remove(int id);
    bool update(int id, const Reservoir& r);
    Reservoir* find(int id);
    void display();
};

#endif