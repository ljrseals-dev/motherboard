#include "jowiphon/runtime.hpp"

namespace jowiphon {

Runtime::Runtime() = default;
Runtime::~Runtime() = default;

Result<Agent*> Runtime::spawn(std::string name, std::size_t arena_bytes, Agent::Entry entry) {
    if (by_name_.contains(name)) return std::unexpected(Error::AlreadyExists);
    auto agent = std::make_unique<Agent>(std::move(name), Arena(arena_bytes), std::move(entry));
    auto* raw = agent.get();
    auto st = raw->start();
    if (!st) return std::unexpected(st.error());
    by_name_[std::string(raw->name())] = raw;
    agents_.push_back(std::move(agent));
    return raw;
}

Result<void> Runtime::run_once() {
    for (auto& a : agents_) {
        if (a->state() == AgentState::Runnable || a->state() == AgentState::Running) {
            auto r = a->step();
            if (!r && r.error() != Error::Again) return r;
        }
    }
    return {};
}

Result<void> Runtime::run_until_idle(std::size_t max_rounds) {
    for (std::size_t i = 0; i < max_rounds; ++i) {
        bool any = false;
        for (auto& a : agents_) {
            if (a->state() == AgentState::Runnable || a->state() == AgentState::Running) {
                any = true;
                break;
            }
        }
        if (!any) return {};
        auto r = run_once();
        if (!r) return r;
    }
    return std::unexpected(Error::Again);
}

}  // namespace jowiphon
