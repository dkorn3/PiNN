#include <pinn/gpu/runtime.h>

#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

bool test_case(
    pinn::gpu::Runtime& gpu,
    const char* name,
    std::size_t M,
    std::size_t N,
    std::size_t K,
    const std::vector<float>& A,
    const std::vector<float>& B,
    const std::vector<float>& expected
) {
    std::vector<float> output(M * N, -999.0f);
    gpu.matmul(A.data(), B.data(), output.data(), M, N, K);

    for (std::size_t i = 0; i < output.size(); ++i) {
        if (std::fabs(output[i] - expected[i]) > 1e-4f) {
            std::cerr << "FAIL: " << name
                      << ", index " << i
                      << ", expected " << expected[i]
                      << ", got " << output[i] << '\n';
            return false;
        }
    }

    std::cout << "PASS: " << name << '\n';
    return true;
}

bool test_null_pointer(pinn::gpu::Runtime& gpu) {

    const std::vector<float> B = {1, 2, 3, 4};
    std::vector<float> C(4);

    try {
        gpu.matmul(nullptr, B.data(), C.data(), 2, 2, 2);
    } catch (const std::invalid_argument&) {
        std::cout << "PASS: null pointer rejection\n";
        return true;
    }

    std::cerr << "FAIL: null pointer was not rejected\n";
    return false;
}

bool test_runtime_reuse(pinn::gpu::Runtime& gpu) {
    const std::vector<float> A = {1, 2, 3, 4};
    const std::vector<float> B = {5, 6, 7, 8};
    std::vector<float> C(4);

    const std::vector<float> expected = {19, 22, 43, 50};

    for (int i = 0; i < 2; ++i) {
        gpu.matmul(A.data(), B.data(), C.data(), 2, 2, 2);
    }

    for (std::size_t i = 0; i < C.size(); ++i) {
        if (std::fabs(C[i] - expected[i]) > 1e-4f) {
            std::cerr << "FAIL: Runtime reuse, index " << i << '\n';
            return false;
        }
    }

    std::cout << "PASS: Runtime repeated-call reuse\\n";
    return true;
}

int main() {
    pinn::gpu::Runtime gpu;
    int failures = 0;
    int tests = 0;

    ++tests;
    failures += !test_case(
        gpu,
        "rectangular multiplication",
        2, 2, 3,
        {1, 2, 3, 4, 5, 6},
        {7, 8, 9, 10, 11, 12},
        {58, 64, 139, 154}
    );

    ++tests;
    failures += !test_case(
        gpu,
        "non-multiple-of-16 dimensions",
        3, 5, 3,
        {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        },
        {
            1, 2, 3, 4, 5,
            6, 7, 8, 9, 10,
            11, 12, 13, 14, 15
        },
        {
            46, 52, 58, 64, 70,
            100, 115, 130, 145, 160,
            154, 178, 202, 226, 250
        }
    );

    ++tests;
    failures += !test_case(
        gpu,
        "identity multiplication",
        3, 3, 3,
        {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        },
        {
            1, 0, 0,
            0, 1, 0,
            0, 0, 1
        },
        {
            1, 2, 3,
            4, 5, 6,
            7, 8, 9
        }
    );

    ++tests;
    failures += !test_null_pointer(gpu);

    ++tests;
    failures += !test_runtime_reuse(gpu);

    std::cout << "\nTests passed: "
              << tests - failures << "/" << tests << '\n';

    return failures == 0 ? 0 : 1;
}
