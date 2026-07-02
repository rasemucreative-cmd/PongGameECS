#ifndef __SCENEMANAGER_H__
#define __SCENEMANAGER_H__

#include <memory>

class IScene;

class SceneManager{
    public:
    std::unique_ptr<IScene> mCurrentScene;
    std::vector<void*> userdata;
};

#endif /* __SCENEMANAGER_H__ */
