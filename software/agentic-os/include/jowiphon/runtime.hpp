#pragma once
/**
 * Agent Runtime — owns agents, schedules cooperative steps (C++23).
 */
#include "agent.hpp"
#include "types.hpp"
#include <memory>
#include <unordered_map>
#include <vector>

namespace jowiphon {

class Runtime {
public:
    Runtime();
    ~Runtime();

    Result<Agent*> spawn(std::string name, std::size_t arena_bytes, Agent::Entry entry);
    Result<void> run_once();   // one cooperative round over runnable agents
    Result<void> run_until_idle(std::size_t max_rounds = 1024);

    [[nodiscard]] std::size_t agent_count() const noexcept { return agents_.size(); }

private:
    std::vector<std::unique_ptr<Agent>> agents_;
    std::unordered_map<std::string, Agent*> by_name_;
};

}  // namespace jowiphon
