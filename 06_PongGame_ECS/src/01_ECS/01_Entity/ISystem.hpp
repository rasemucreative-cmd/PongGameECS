#ifndef __ISYSTEM_HPP__
#define __ISYSTEM_HPP__

struct ISystem{
    virtual ~ISystem() = default;
    virtual void update(class Registry& _registry) = 0;
};

#endif /* __ISYSTEM_HPP__ */
