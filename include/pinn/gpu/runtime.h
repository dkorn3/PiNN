#pragma once

#include <cstddef>
#include <memory>

namespace pinn::gpu {

class Runtime {
public:
    Runtime();
    ~Runtime();

    Runtime(Runtime&&) noexcept;
    Runtime& operator=(Runtime&&) noexcept;

    Runtime(const Runtime&) = delete;
    Runtime& operator=(const Runtime&) = delete;

    void matmul(
        const float* A,
        const float* B,
        float* C,
        std::size_t M,
        std::size_t N,
        std::size_t K
    );

    void relu(
        const float* input,
        float* output,
        std::size_t size
    );

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

} // namespace pinn::gpu
