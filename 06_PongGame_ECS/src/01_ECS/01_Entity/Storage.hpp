#ifndef __STORAGE_HPP__
#define __STORAGE_HPP__

#include <unordered_map>
#include <tuple>
#include <algorithm>
#include <assert.h>
#include "Entity.hpp"
#include "StorageInterface.hpp"
#include "SparseSet.hpp"

template<typename T>
class Storage : public StorageInterface
{
    SparseSet<T> container;
    public:    
    Storage() = default;
    virtual ~Storage() = default;

    void add(Entity _index, const T& _component){
        container.insert(_index, _component);
    }

    bool has(Entity _index) const {
        return container.contains(_index);
    }
/*
    Iterator begin() {
        return container.begin();
    }

    Iterator end() {
        return container.end();
    }
*/
    T& get(Entity _index) {
        return container.get(_index);
    }

    bool eraseComponent(Entity _index) override {
        container.remove(_index);
        return true;
    }
    
    size_t size() const override {
        return container.size();
    }

    Entity entityAt(size_t _index) const {
        return container.entityAt(_index);
    }

    T& componentAt(size_t _index) const {
        return container.componentAt(_index);
    }

    //size_t empty(){
    //    return container.empty();
    //}
};

#endif /* __STORAGE_HPP__ */
