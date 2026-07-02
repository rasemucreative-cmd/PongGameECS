#ifndef __ISCENE_H__
#define __ISCENE_H__

#include <memory>
class SceneManager;
using share = std::shared_ptr<SceneManeger>;

class IScene{
    public:
    virtual ~IScene() = default;
    virtual void enter(share _manager) = 0;
    virtual void update() = 0;
    virtual void exit() = 0;
};

#endif /* __ISCENE_H__ */
