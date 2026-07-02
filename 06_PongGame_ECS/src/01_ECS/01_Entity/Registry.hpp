#ifndef __REGISTRY_HPP__
#define __REGISTRY_HPP__

#include <unordered_map>
#include <memory>
#include <typeindex>
#include <assert.h>

#include "Storage.hpp"
#include "View.hpp"

class Registry {
private:

    using Container = std::unordered_map<std::type_index, std::shared_ptr<StorageInterface>>;

    std::vector<Entity> freeEntityPool;
    Entity mNextEntity = 1;
    Container storages_;

public:

    Registry() = default;
    ~Registry() = default;

    Entity createEntity(){
        if(!freeEntityPool.empty()){
            Entity e = freeEntityPool.back();
            freeEntityPool.pop_back();
            return e;
        }
        return mNextEntity++;
    }

    template<typename T>
    void add(Entity e, T&& component){
        getStorage<std::decay_t<T>>().add(e, std::forward<T>(component));
    }


    template<typename ... Components>
    void add(Entity e, Components&&... components){
        (add<std::decay_t<Components>>(e, std::forward<Components>(components)), ...);
    }

    template<typename T>
    bool removeComponent(Entity e){
        auto* storage = tryGetStorage<T>();
        if(storage == nullptr){
            return false;
        }
        if(storage->has(e)){
            storage->eraseComponent(e);
            return true;
        }
        return false;
    }

    template<typename T>
    bool isNotEmpty(){
        return storages_.find(std::type_index(typeid(T))) != storages_.end();
    }

    template<typename T>
    Storage<T>& getStorage(){

        auto key = std::type_index(typeid(T));

        auto it = storages_.find(key);

        if(it == storages_.end()){
            auto storage =
                std::make_shared<Storage<T>>();

            it = storages_.emplace(key,storage).first;
        }

        auto* ptr = dynamic_cast<Storage<T>*>(it->second.get());
        return *ptr;
    }

    template<typename T>
    Storage<T>* tryGetStorage(){
        auto key = std::type_index(typeid(T));

        auto it = storages_.find(key);

        if(it == storages_.end()){
            return nullptr;
        }

        auto* ptr = dynamic_cast<Storage<T>*>(it->second.get());
        return ptr;
    }

    template<typename T>
    const Storage<T>* tryGetStorage() const {
        auto key = std::type_index(typeid(T));

        auto it = storages_.find(key);

        if(it == storages_.end()){
            return nullptr;
        }

        return dynamic_cast<Storage<T>*>(it->second.get());
    }

    void destroyEntity(Entity _entity){
        for(auto& [key,storage] : storages_){
           storage->eraseComponent(_entity);
        }  
        freeEntityPool.push_back(_entity);
    }

    template<typename ... Components>
    auto view(){
        return View<Registry, false, Components ...>(*this);
    }

    template<typename ... Components>
    auto viewEntity(){
        return View<Registry, true, Components ...>(*this);
    }
};

#endif
