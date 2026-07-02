#ifndef __GAMEOVERSCENE_H__
#define __GAMEOVERSCENE_H__

#include "IScene.h"
#include "01_ECS/01_Entity/Registry.hpp"
#include "01_ECS/01_Entity/SystemScheduler.hpp"

class GameOverScene : public IScene{
    Registry mRegistry;
    SystemScheduler mScheduler;
    public:
    virtual ~GameOverScene() = default;
    void enter(share _manager) override;
    void update() override;
    void exit() override;
};

#endif /* __GAMEOVERSCENE_H__ */
