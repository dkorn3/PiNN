#include <pinn/gpu/runtime.h>
#include "internal/matmul.h"
#include "internal/relu.h"

#include <map>
#include <memory>
#include <stdexcept>
#include <tuple>

namespace pinn::gpu {

struct Runtime::Impl {
    using Shape = std::tuple<std::size_t, std::size_t, std::size_t>;

    std::map<Shape, std::unique_ptr<Matmul>> matmuls;
    std::map<std::size_t, std::unique_ptr<ReluContext>> relus;

    void execute_matmul(
        const float* A, const float* B, float* C,
        std::size_t M, std::size_t N, std::size_t K
    ) {
        Shape shape{M, N, K};

        auto& context = matmuls[shape];
        if (!context) {
            context = std::make_unique<Matmul>(M, N, K);
        }

        context->compute(A, B, C);
    }

    void execute_relu(
        const float* input, float* output, std::size_t size
    ) {
        auto& context = relus[size];
        if (!context) {
            context = std::make_unique<ReluContext>(size);
        }

        context->relu(input, output);
    }
};

Runtime::Runtime() : impl_(std::make_unique<Impl>()) {}
Runtime::~Runtime() = default;
Runtime::Runtime(Runtime&&) noexcept = default;
Runtime& Runtime::operator=(Runtime&&) noexcept = default;

void Runtime::matmul(
    const float* A, const float* B, float* C,
    std::size_t M, std::size_t N, std::size_t K
) {
    if (!impl_) {
        throw std::logic_error("runtime: moved-from object");
    }
    impl_->execute_matmul(A, B, C, M, N, K);
}

void Runtime::relu(
    const float* input, float* output, std::size_t size
) {
    if (!impl_) {
        throw std::logic_error("runtime: moved-from object");
    }
    impl_->execute_relu(input, output, size);
}

} // namespace pinn::gpu
