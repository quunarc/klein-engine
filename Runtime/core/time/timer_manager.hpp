#pragma once

#include "time.hpp"

namespace Klein
{

class TimerManager {
public:
    static TimerManager& Get() {
        static TimerManager instance;
        return instance;
    }

    void register_timer(Timer* timer) {
        m_timers[timer->get_id()] = timer;
    }

    void deregister_timer(TimerID id) {
        m_timers.erase(id);
    }

    void tick(float dt) {
        std::vector<TimerID> finished;

        for (auto& [id, timer] : m_timers) {
            timer->update(dt);

            if (timer->is_done()) {
                finished.push_back(id);
            }
        }

        for (TimerID id : finished) {
            m_timers.erase(id);
        }
    }

private:
    TimerManager() = default;

    std::unordered_map<TimerID, Timer*> m_timers;
};

}
