#include "time.hpp"
#include "timer_manager.hpp"

namespace Klein {

Timer::Timer(float duration, std::function<void()> on_complete, TimerMode mode)
            : m_id(generate_id())
            , m_duration(duration)
            , m_elapsed(0.0f)
            , m_on_complete(on_complete)
            , m_mode(mode)
            , m_done(false)
{
    TimerManager::Get().register_timer(this);
}

Timer::~Timer() {
    TimerManager::Get().deregister_timer(m_id);
}

// we use delta_time to add to elapsed time because engine could be running at
// variable frame rates which might not directly translate to the actual passed time
// I mean that's the whole purpose of delta time!!
void Timer::update(float delta_time)
{
    if (m_done) return;

    m_elapsed += delta_time;

    if (m_elapsed >= m_duration) {
        m_on_complete();

        if (m_mode == TimerMode::Repeat) {
            m_elapsed -= m_duration;
        } else {
            m_done    = true;
            m_elapsed = m_duration;
        }
    }
}

void Time::tick() {
    auto now = SC_Clock::now();

    m_delta = std::chrono::duration<float>(now - m_last_frame).count();
    m_total = std::chrono::duration<float>(now - m_start).count();

    m_last_frame = now;
}

StopWatch::StopWatch() {
    m_start = HR_Clock::now();
}

void StopWatch::reset() {
    m_start = HR_Clock::now();
}

float StopWatch::elapsed_time_ns() {
    return std::chrono::duration_cast<std::chrono::nanoseconds>(HR_Clock::now() - m_start).count();
}

float StopWatch::elapsed_time_ms() {
    return elapsed_time_s() * 1000.0f;
}

float StopWatch::elapsed_time_s() {
    return elapsed_time_ns() * 0.001f * 0.001f * 0.001f;
}

}
