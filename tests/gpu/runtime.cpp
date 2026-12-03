#include <pinn/gpu/runtime.h>

#include <cmath>
#include <iostream>
#include <vector>

int main() {
    pinn::gpu::Runtime gpu;

    // Matmul: 2x2 * 2x2
    const float A[] = {1, 2, 3, 4};
    const float B[] = {5, 6, 7, 8};
    float C[4] = {};

    gpu.matmul(A, B, C, 2, 2, 2);
    gpu.matmul(A, B, C, 2, 2, 2);

    const float expected[] = {19, 22, 43, 50};

    for (int i = 0; i < 4; ++i) {
        if (std::fabs(C[i] - expected[i]) > 1e-5f) {
            std::cerr << "Matmul failed\n";
            return 1;
        }
    }

    // ReLU: reuse the same size.
    const float input[] = {-2, -1, 0, 1, 2};
    float output[5] = {};

    gpu.relu(input, output, 5);
    gpu.relu(input, output, 5);

    const float relu_expected[] = {0, 0, 0, 1, 2};

    for (int i = 0; i < 5; ++i) {
        if (std::fabs(output[i] - relu_expected[i]) > 1e-5f) {
            std::cerr << "ReLU failed\n";
            return 1;
        }
    }

    std::cout << "Runtime tests passed.\n";
    return 0;
}
