#pragma once

#include <chrono>

namespace Klein {

using HR_Time = std::chrono::time_point<std::chrono::high_resolution_clock>;
using HR_Clock = std::chrono::high_resolution_clock;
using SC_Time = std::chrono::time_point<std::chrono::steady_clock>;
using SC_Clock = std::chrono::steady_clock;

enum class TimerMode {
    OneShot,
    Repeat
};

// Timer that counts backwards and executes a function on completion. Can be one shot or repeating.
// Currently it can only execute functions with void ret type and no args.
//
// NOTE: Right now Timer is very flawed. It requires a custom update function in the game loop.
// OneShot timers are supposed to be destroyed once their job is completed, this implementation
// would cause the engine to crash on using update.
//
class Timer {

// TODO: make a better implementation using TimeManager class.
public:
    Timer(float duration, std::function<void()> on_complete, TimerMode mode = TimerMode::OneShot)
        : m_duration(duration)
        , m_on_complete(on_complete)
        , m_mode(mode)
        , m_elapsed(0.0f)
        , m_done(false) {}

    void update(float delta_time);

    inline float get_progress() const { return m_elapsed / m_duration; }
    inline float get_remaining() const { return m_done ? 0.0f : (m_duration - m_elapsed); }
    inline bool  is_done() const { return m_done; }


private:
    float                   m_duration;
    std::function<void()>   m_on_complete;
    TimerMode               m_mode;
    float                   m_elapsed;
    bool                    m_done;
};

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

// StopWatch is... well stopwatch.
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
