#ifndef __GAMESCENE_H__
#define __GAMESCENE_H__

#include "IScene.h"
#include "01_ECS/01_Entity/Registry.hpp"
#include "01_ECS/01_Entity/SystemScheduler.hpp"

class GameScene : public IScene{
    Registry mRegistry;
    SystemScheduler mScheduler;
    public:
    virtual ~GameScene() = default;
    void enter(share _manager) override;
    void update() override;
    void exit() override;
};

#endif /* __GAMESCENE_H__ */
