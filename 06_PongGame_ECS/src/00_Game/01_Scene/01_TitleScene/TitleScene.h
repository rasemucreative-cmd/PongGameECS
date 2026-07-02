#ifndef __TITLESCENE_H__
#define __TITLESCENE_H__

#include "IScene.h"
#include "00_SceneManager/SceneManager.h"
#include "01_ECS/01_Entity/Registry.hpp"
#include "01_ECS/01_Entity/SystemScheduler.hpp"

class TitleScene : public IScene{
    Registry mRegistry;
    SystemScheduler mScheduler;
    public:
    virtual ~TitleScene() = default;
    void enter(share _manager) override;
    void update() override;
    void exit() override;
};


#endif /* __TITLESCENE_H__ */
