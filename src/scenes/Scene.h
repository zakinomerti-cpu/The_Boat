//
// Created by xinitrix on 01.01.2027.
//

#ifndef THE_BOAT_SCENE_H
#define THE_BOAT_SCENE_H

#include "../wndclasses.h"

struct Scene {
    virtual ~Scene() = default;

    virtual int init(MYD3DWINDOW* dx, MYMAINWINDOW* wnd);
    virtual int process();
    virtual void destroy();
    virtual int restart();
};


#endif //THE_BOAT_SCENE_H
