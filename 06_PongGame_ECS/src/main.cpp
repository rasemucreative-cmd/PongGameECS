
#include <iostream>
#include <string>

#include "01_ECS/01_Entity/Registry.hpp"
#include "01_ECS/02_Component/Position.hpp"
#include "01_ECS/02_Component/Velocity.hpp"

int main(){
    Registry reg;
    Entity e1 = reg.createEntity();
    Entity e2 = reg.createEntity();
    Entity e3 = reg.createEntity();
    reg.add<Position>(e1,{1,1});
    reg.add<Position>(e2,{2,2});
    reg.add<Position>(e3,{3,3});

    // for(auto&& [entity,pos,vel] : reg.template view<Position,Velocity>()){
    //     std::cout << std::to_string(entity) << std::endl;
        // std::cout << std::to_string(pos.x) << " " << std::to_string(pos.y) << std::endl;
        // std::cout << std::to_string(vel.dx) << " " << std::to_string(vel.dy) << std::endl;
    // }

    reg.destroyEntity(e2);

    for(auto [entity,pos] : reg.template view<Position>()){
        std::cout << std::to_string(entity) << " "
                    << std::to_string(pos.x) << " "
                    << std::to_string(pos.y) << std::endl;
    }
    return 0;
}