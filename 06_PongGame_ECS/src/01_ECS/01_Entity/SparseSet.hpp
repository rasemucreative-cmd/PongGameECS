#ifndef __SPARSESET_HPP__
#define __SPARSESET_HPP__

#include <vector>
#include <limits>
#include <utility>

#include "Entity.hpp"

template<typename T>
class SparseSet{
    static constexpr size_t INVALID =
        std::numeric_limits<size_t>::max();

    std::vector<size_t> mSparse;
    std::vector<Entity> mDenseEntities;
    std::vector<T> mComponents;

    public:

    bool contains(Entity _entity) const {
        if(_entity >= mSparse.size()){
            return false;
        }
        return mSparse[_entity] != INVALID;
    }

    T& get(Entity _entity){
        return mComponents[mSparse[_entity]];
    }

    const T& get(Entity _entity) const{
        assert(contains(_entity));
        return mComponents[mSparse[_entity]];
    }

    void insert(Entity _entity, const T& _component){
        if(_entity >= mSparse.size()){
            mSparse.resize(_entity + 1, INVALID);
        }
        if(contains(_entity)){
            get(_entity) = _component;
            return;
        }
        mSparse[_entity] = mDenseEntities.size();
        mDenseEntities.push_back(_entity);
        mComponents.push_back(_component);
    }

    void remove(Entity _entity){
        if(!contains(_entity)) return;

        size_t removeIndex = mSparse[_entity];
        size_t lastIndex = mDenseEntities.size() - 1;
        Entity lastEntity = mDenseEntities[lastIndex];
        mDenseEntities[removeIndex] = mDenseEntities[lastIndex];
        mComponents[removeIndex] = std::move(mComponents[lastIndex]);
        mSparse[lastEntity] = removeIndex;

        mDenseEntities.pop_back();
        mComponents.pop_back();
        mSparse[_entity] = INVALID;

        return;
    }

    size_t size() const {
        return mDenseEntities.size();
    }

    Entity entityAt(size_t _index) const {
        return mDenseEntities[_index];
    }

    T& componentAt(size_t _index){
        return mComponents[_index];
    }

    const T& componentAt(size_t _index) const {
        return mComponents[_index];
    }

};

#endif /* __SPARSESET_HPP__ */