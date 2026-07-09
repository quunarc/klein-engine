#include "profiler.hpp"
#include "platform/logger.hpp"

#include <core/time/time.hpp>

namespace Klein
{

Profiler::Profiler(const char* name, ProfilerDB& profiler_db) : m_name(name), m_profiler_db(profiler_db)
{
    m_time = MakeUptr<StopWatch>();
}

Profiler::~Profiler()
{
    m_profiler_db.profiler_data.push_back({m_time->elapsed_time_ms(), m_name});
}

}
