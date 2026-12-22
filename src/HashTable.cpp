#include"HashTable.h"
int HashTable::hashFunction(int id) const {
    return id % TABLE_SIZE;
}
void HashTable::build(const std::vector<Reservoir>& data) {
    clear();

    for (int i = 0; i < static_cast<int>(data.size()); ++i) {
        int id = data[i].id;
        int pos = hashFunction(id);

        HashNode node;
        node.id = id;
        node.index = i;

        buckets[pos].push_back(node);
    }
}
int HashTable::find(int id) const {
    int pos = hashFunction(id);

    for (const HashNode& node : buckets[pos]) {
        if (node.id == id) {
            return node.index;
        }
    }

    return -1;
}
void HashTable::clear() {
    for (int i = 0; i < TABLE_SIZE; ++i) {
        buckets[i].clear();
    }
}
