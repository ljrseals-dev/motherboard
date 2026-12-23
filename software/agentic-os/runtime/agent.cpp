#include "jowiphon/agent.hpp"

namespace jowiphon {

Agent::Agent(std::string name, Arena arena, Entry entry)
    : name_(std::move(name)), arena_(std::move(arena)), entry_(std::move(entry)) {}

Agent::Agent(Agent&& o) noexcept
    : name_(std::move(o.name_)),
      arena_(std::move(o.arena_)),
      entry_(std::move(o.entry_)),
      state_(o.state_),
      channels_(std::move(o.channels_)) {
    o.state_ = AgentState::Failed;
}

Agent& Agent::operator=(Agent&& o) noexcept {
    if (this != &o) {
        name_ = std::move(o.name_);
        arena_ = std::move(o.arena_);
        entry_ = std::move(o.entry_);
        state_ = o.state_;
        channels_ = std::move(o.channels_);
        o.state_ = AgentState::Failed;
    }
    return *this;
}

Result<void> Agent::start() {
    if (state_ != AgentState::Created) return std::unexpected(Error::Invalid);
    state_ = AgentState::Runnable;
    return {};
}

Result<void> Agent::step() {
    if (state_ != AgentState::Runnable && state_ != AgentState::Running)
        return std::unexpected(Error::Invalid);
    state_ = AgentState::Running;
    auto r = entry_(*this);
    if (!r) {
        state_ = AgentState::Failed;
        return r;
    }
    state_ = AgentState::Completed;
    return {};
}

void Agent::attach_channel(std::string label, Channel ch) {
    channels_.emplace_back(std::move(label), std::move(ch));
}

Channel* Agent::find_channel(StringView label) {
    for (auto& [name, ch] : channels_) {
        if (name == label) return &ch;
    }
    return nullptr;
}

}  // namespace jowiphon
