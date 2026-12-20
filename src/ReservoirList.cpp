#include "ReservoirList.h"
#include <stdexcept>

ReservoirList::ReservoirList(int initialCapacity) {
    if(initialCapacity<1){
        initialCapacity=1;
    }
    capacity=initialCapacity;
    length=0;
    data=new Reservoir[capacity];
    // TODO：初始化 length、capacity，并申请数组空间
}

ReservoirList::~ReservoirList() {
    delete []data;
    data=nullptr;
    // TODO：释放动态申请的数组
}

int ReservoirList::size() const {
    return length;
}

bool ReservoirList::add(const Reservoir& r) {
    for(int i=0;i<length;i++){
        if(data[i].id==r.id){
            return false;
        }
    }
    if(length>=capacity){
        expand();
    }
    data[length]=r;
    length++;
    // TODO：容量不足时调用 expand()，然后插入数据
    return true;
}

bool ReservoirList::remove(int id) {
    int pos=-1;    
    for(int i=0;i<length;i++){
        if(data[i].id==id){
            pos=i;            
            break;
        }
    }
    if(pos==-1){
        return false;
    }
    
    for(int i=pos;i<length-1;i++){
        data[i]=data[i+1];
    }
    length--;
    return true;
    
    
    // TODO：根据 id 查找并删除元素
}

bool ReservoirList::update(int id, const Reservoir& r) {
    int pos=-1;
    for(int i=0;i<length;i++){
        if(id==data[i].id){
            pos=i;
            break;
        }
    }
    if(pos==-1){
        return false;
    }
    for(int i=0;i<length;i++){
        if(i!=pos&&data[i].id==r.id){
            return false;
        }
    }
    data[pos]=r;
    return true;
    // TODO：根据 id 找到元素并更新
    
}

Reservoir* ReservoirList::findById(int id) {
    for(int i=0;i<length;i++){
        if(id==data[i].id){
            return &data[i];
        }
    }
    // TODO：查找并返回指针，找不到返回 nullptr
    return nullptr;
}//找到后可以修改水库

const Reservoir* ReservoirList::findById(int id) const {
    for(int i=0;i<length;i++){
        if(id==data[i].id){
            return &data[i];
        }
    }
    return nullptr;
}//找到后只能查看不能修改

Reservoir& ReservoirList::at(int index) {
    // TODO：检查下标是否合法，返回可修改引用
    if (index < 0 || index >= length) {
        throw std::out_of_range("索引越界");
    }
    return data[index];
}

const Reservoir& ReservoirList::at(int index) const {
    // TODO：检查下标是否合法，返回只读引用
    if (index < 0 || index >= length) {
        throw std::out_of_range("索引越界");
    }
    return data[index];
}

void ReservoirList::clear() {
    length = 0;
}

void ReservoirList::expand() {
    int newcapacity=capacity*2;
    Reservoir*newData=new Reservoir[newcapacity];
    for(int i=0;i<length;i++){
        newData[i]=data[i];
    }
    delete []data;
    data=newData;
    capacity=newcapacity;
    // TODO：扩容，例如 capacity *= 2，复制旧数据并释放旧数组
}
