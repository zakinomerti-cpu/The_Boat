//
// Created by xinitrix on 31.12.2026.
//

#ifndef THE_BOAT_MIDIPLAYER_H
#define THE_BOAT_MIDIPLAYER_H


class MidiSound {
public:
    void load();
    void play();
    void pause();
    void resume();
    void set_loop(bool loop);
    void set_volume(float volume);
    void shot_play();
private:
};


#endif //THE_BOAT_MIDIPLAYER_H
