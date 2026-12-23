#pragma once
/**
 * First-class Agent abstraction (C++23).
 */
#include "arena.hpp"
#include "channel.hpp"
#include "types.hpp"
#include <functional>
#include <string>
#include <vector>

namespace jowiphon {

enum class AgentState {
    Created,
    Runnable,
    Running,
    Blocked,
    Completed,
    Failed
};

class Agent {
public:
    using Entry = std::function<Result<void>(Agent&)>;

    Agent(std::string name, Arena arena, Entry entry);
    Agent(const Agent&) = delete;
    Agent& operator=(const Agent&) = delete;
    Agent(Agent&&) noexcept;
    Agent& operator=(Agent&&) noexcept;
    ~Agent() = default;

    [[nodiscard]] StringView name() const noexcept { return name_; }
    [[nodiscard]] AgentState state() const noexcept { return state_; }
    [[nodiscard]] Arena& arena() noexcept { return arena_; }

    Result<void> start();
    Result<void> step();  // single cooperative step (for testing / determinism)

    void attach_channel(std::string label, Channel ch);
    Channel* find_channel(StringView label);

private:
    std::string name_;
    Arena arena_;
    Entry entry_;
    AgentState state_ = AgentState::Created;
    std::vector<std::pair<std::string, Channel>> channels_;
};

}  // namespace jowiphon
