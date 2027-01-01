//
// Created by xinitrix on 31.12.2026.
//

#ifndef THE_BOAT_MIDIPLAYER_H
#define THE_BOAT_MIDIPLAYER_H

#include <windows.h>
#include <mmsystem.h>
#include <cstdio>
#include "dylink.h"

class MidiSound {
public:
    MidiSound() : m_id(0), m_loop(false), m_loaded(false) {}
    ~MidiSound() { close(); }

    void destroy() {
        close();
    }

    void load(const char* filepath) {
        close();
        static int next_id = 1;
        m_id = next_id++;

        char cmd[512];
        dylink::sprintf(cmd, "open \"%s\" type sequencer alias mid_%d",
                        filepath, m_id);
        if (mciSendStringA(cmd, nullptr, 0, nullptr) == 0) {
            m_loaded = true;
        }
    }

    void play() {
        if (!m_loaded) return;
        char cmd[128];
        if (m_loop) {
            dylink::sprintf(cmd, "play mid_%d from 0 repeat", m_id);
        } else {
            dylink::sprintf(cmd, "play mid_%d from 0", m_id);
        }
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    void pause() {
        if (!m_loaded) return;
        char cmd[64];
        dylink::sprintf(cmd, "pause mid_%d", m_id);
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    void resume() {
        if (!m_loaded) return;
        char cmd[64];
        dylink::sprintf(cmd, "resume mid_%d", m_id);
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

    void set_loop(bool loop) {
        m_loop = loop;
    }

    void set_volume(float volume) {
        if (volume < 0.0f) volume = 0.0f;
        if (volume > 1.0f) volume = 1.0f;
        unsigned short ch = (unsigned short)(volume * 65535.0f);
        DWORD dwVol = ((DWORD)ch << 16) | ch;
        midiOutSetVolume((HMIDIOUT)0, dwVol);
    }

    void shot_play() {
        if (!m_loaded) return;
        char cmd[64];
        dylink::sprintf(cmd, "play mid_%d from 0", m_id);
        mciSendStringA(cmd, nullptr, 0, nullptr);
    }

private:
    int m_id;
    bool m_loop;
    bool m_loaded;

    void close() {
        if (!m_loaded) return;
        char cmd[64];
        dylink::sprintf(cmd, "close mid_%d", m_id);
        mciSendStringA(cmd, nullptr, 0, nullptr);
        m_loaded = false;
        dylink::printf("mci shutdown finished\n");
    }
};


#endif //THE_BOAT_MIDIPLAYER_H
