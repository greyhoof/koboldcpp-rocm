// Workaround for ROCm releases that include <cmath> before the HIP math declarations.
#include <__clang_cuda_math_forward_declares.h>
#include_next <__clang_hip_runtime_wrapper.h>