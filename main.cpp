#include <iostream>
#include <unordered_map>
#include <vector>
#include <thread>
#include <chrono>
#include <string>

struct FunctionProfilerData;

std::unordered_map<std::thread::id, std::vector<FunctionProfilerData>> profiler;

struct FunctionProfilerData
{
    std::string name;
    uint32_t frame;
    std::chrono::time_point<std::chrono::high_resolution_clock> start;
    std::chrono::time_point<std::chrono::high_resolution_clock> end;

    bool operator<(const FunctionProfilerData& other) const
    {
        return start < other.start;
    }

    bool operator==(const FunctionProfilerData& other) const
    {
        return start == other.start;
    }

    bool operator<=(const FunctionProfilerData& other) const
    {
        return start <= other.start;
    }
};

struct FunctionProfiler
{
    FunctionProfilerData functionData;

    FunctionProfiler(const char* _name, uint32_t _frame) :
        functionData(_name, _frame, std::chrono::high_resolution_clock::now())
    {
        std::cout << "Created!" << std::endl;
    }


    ~FunctionProfiler()
    {
        functionData.end = std::chrono::high_resolution_clock::now();
        profiler[std::this_thread::get_id()].push_back( std::move(functionData) );
    }
};

#ifndef NDEBUG
    #define PROFILE_FUNCTION(frame) FunctionProfiler prof_obj(__func__, frame);
#else
    #define PROFILE_FUNCTION(frame)
#endif

void lightFunction()
{
    PROFILE_FUNCTION(0)
    for (int i=0; i<49999; i++)
    {
        volatile int x = i * 2;
    }
}

void heavyFunction()
{
    PROFILE_FUNCTION(0)
    for (int i=0; i<99999; i++)
    {
        volatile int y = i / 2;
    }
}

int main()
{
    {
        PROFILE_FUNCTION(0)
        lightFunction();
        heavyFunction();
        std::cout << "Hello Wolrd!" << std::endl;
    }

    for (const auto& thread_data : profiler)
    {
        std::cout << "Thread " << thread_data.first << ": " << std::endl;

        auto& functionsProfilersData = thread_data.second;
        for(const auto& functionData : functionsProfilersData)
        {
            std::cout << "\t" << functionData.name << std::endl;
            std::cout << "\t\t Start: " << functionData.start << std::endl;
            std::cout << "\t\t End: " << functionData.end << std::endl;
            std::cout << "\t\t Frame: " << functionData.frame << std::endl;

        }
    }
    return 0;
}