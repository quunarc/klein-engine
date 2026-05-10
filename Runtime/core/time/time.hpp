#pragma once

#include <chrono>

namespace Klein {

using HR_Time = std::chrono::time_point<std::chrono::high_resolution_clock>;
using HR_Clock = std::chrono::high_resolution_clock;
using SC_Time = std::chrono::time_point<std::chrono::steady_clock>;
using SC_Clock = std::chrono::steady_clock;

using TimerID = uint64_t;

enum class TimerMode {
    OneShot,
    Repeat
};

// Timer that counts backwards and executes a function on completion. Can be one shot or repeating.
// Currently it can only execute functions with void ret type and no args.
class Timer {

public:
    Timer(float duration, std::function<void()> on_complete, TimerMode mode = TimerMode::OneShot);
    ~Timer();

    K_DISABLE_COPY(Timer)

    inline float    get_progress() const   { return m_elapsed / m_duration; }
    inline float    get_remaining() const  { return m_done ? 0.0f : (m_duration - m_elapsed); }
    inline bool     is_done() const        { return m_done; }
    inline TimerID  get_id() const         { return m_id; }
    inline void     stop()                 { m_done = true; }

private:
    friend class TimerManager;
    void update(float delta_time);

private:
    static TimerID generate_id() {
        static TimerID counter = 0;
        return ++counter;
    }

private:
    TimerID                 m_id;
    float                   m_duration;
    std::function<void()>   m_on_complete;
    TimerMode               m_mode;
    float                   m_elapsed;
    bool                    m_done;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// The time class is responsible for general ticking of the engine. It provides delta time.
class Time {
public:
    void tick();
    float delta_time() const                { return m_delta; }
    float engine_total_running_time() const { return m_total; }

private:
    SC_Time m_start      = SC_Clock::now();
    SC_Time m_last_frame = SC_Clock::now();

    float m_delta = 0.0f;
    float m_total = 0.0f;
};

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// StopWatch is... well... stopwatch.
class StopWatch
{
public:
    StopWatch();
    ~StopWatch() = default;

    void reset();

    float elapsed_time_ns();
    float elapsed_time_ms();
    float elapsed_time_s();

private:

private:
    HR_Time m_start;
};

}
