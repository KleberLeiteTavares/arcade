#pragma once

#include "core/cpu/decoding/executor.hpp"

#include <cstdint>
#include <unordered_map>
#include <memory>
#include <optional>

using ExecutorMap = std::unordered_map<uint8_t, std::unique_ptr<Executor>>;

class Decoder
{
private:
    ExecutorMap executors;
    
public:
    explicit Decoder(ExecutorMap executors)
        : executors(std::move(executors))
    {}

    Executor* tryGetExecutor(uint32_t instruction);
};
