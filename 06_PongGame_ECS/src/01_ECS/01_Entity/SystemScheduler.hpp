#ifndef __SYSTEMSCHEDULER_HPP__
#define __SYSTEMSCHEDULER_HPP__

#include <vector>
#include <memory>
#include <algorithm>

#include "./../01_Entity/ISystem.hpp"
#include "./../01_Entity/Registry.hpp"

class SystemScheduler{

    std::vector<std::unique_ptr<ISystem>> systems;

public:
    SystemScheduler(SystemScheduler&) = delete;
    SystemScheduler& operator=(SystemScheduler&) = delete;
    SystemScheduler() = default;
    ~SystemScheduler() = default;
    
    template<typename T>
    void addScheduler(){
        static_assert(
            std::is_base_of_v<ISystem,T>,
            "T must derive from ISystem"
        );
        auto temp = std::make_unique<T>();
        auto result = std::find(systems.begin(),systems.end(),temp);
        if(result == systems.end()){
            static_assert("This system is already registered.");
            return;
        }
        systems.emplace_back(std::move(temp));
    }

    void update(Registry& _registry) {
        for(auto& system : systems){
            system->update(_registry);
        }
    }
};

#endif /* __SYSTEMSCHEDULER_HPP__ */
