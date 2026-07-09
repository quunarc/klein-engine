#pragma once

namespace Klein
{

class StopWatch;
struct ProfilerDB;

struct ProfilerRecordedData
{
    float time_ms;
    const char* name;
};

class Profiler
{
public:
    Profiler(const char* name, ProfilerDB& profiler_db);
    ~Profiler();

private:
    Uptr<StopWatch> m_time;
    const char* m_name;
    ProfilerDB& m_profiler_db;

};

struct ProfilerDB
{
    std::vector<ProfilerRecordedData> profiler_data;
};

#define CONCAT_HIDDEN_PROFILER(x, y) x ## y
#define CONCAT_PROFILER(x, y) CONCAT_HIDDEN_PROFILER(x, y)

#define PROFILE_FUNC(prof_db)  ::Klein::Profiler CONCAT_PROFILER(profile, __LINE__)(__FUNCTION__, prof_db);
#define PROFILE_FUNC_EXPLICIT(name, prof_db)  ::Klein::Profiler CONCAT_PROFILER(profile, __LINE__)(name, prof_db);

}
