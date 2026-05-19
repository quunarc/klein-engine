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

    Timer& create_timer(float duration, const std::function<void()>& on_complete, TimerMode mode = TimerMode::OneShot)
    {
        auto timer = std::make_unique<Timer>(duration, on_complete, mode);
        Timer* ptr = timer.get(); // Return raw pointer for the user to keep track of if they want
        m_timers[ptr->get_id()] = std::move(timer);
        return *ptr;
    }

    Timer& get_timer(TimerID id) { return *m_timers[id]; }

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

    std::unordered_map<TimerID, std::unique_ptr<Timer>> m_timers;
};

}
