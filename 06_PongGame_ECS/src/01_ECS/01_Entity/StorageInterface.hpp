#ifndef __STORAGEINTERFACE_HPP__
#define __STORAGEINTERFACE_HPP__

#include "Entity.hpp"

class StorageInterface
{
public:
    virtual ~StorageInterface() = default;
    virtual size_t size() const = 0;
    virtual bool eraseComponent(Entity e) = 0;
};

#endif /* __STORAGEINTERFACE_HPP__ */