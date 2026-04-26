#include <benchmark/benchmark.h>
#include <cstring>
#include <vector>

#include "../../../src/openssl/sha256.hpp"

namespace sha
{
namespace benchmarks
{
// Helper function to generate test data
std::vector<unsigned char> generate_data(size_t size, unsigned char pattern = 0xAA)
{
    std::vector<unsigned char> data(size);
    for (size_t i = 0; i < size; ++i)
    {
        data[i] = static_cast<unsigned char>((pattern + i) % 256);
    }
    return data;
}

// Benchmark: SHA256 parameterized by input size (powers of 2)
static void BenchSha256_VariableSize(benchmark::State& state)
{
    size_t size = state.range(0);
    auto data = generate_data(size);
    unsigned char hash[EVP_MAX_MD_SIZE];

    for (auto _ : state)
    {
        sha256(data.data(), data.size(), hash);
    }

    state.SetItemsProcessed(state.iterations() * size);
}
BENCHMARK(BenchSha256_VariableSize)->RangeMultiplier(2)->Range(8, 8 * 1024);

// Benchmark: SHA256 parameterized by input size (powers of 2)
static void BenchSha256Class_VariableSize(benchmark::State& state)
{
    size_t size = state.range(0);
    auto data = generate_data(size);
    unsigned char hash[EVP_MAX_MD_SIZE];
    Sha256 sha256;

    for (auto _ : state)
    {
        sha256.hash(data.data(), data.size(), hash);
    }

    state.SetItemsProcessed(state.iterations() * size);
}
BENCHMARK(BenchSha256Class_VariableSize)->RangeMultiplier(2)->Range(8, 8 * 1024);
} // namespace benchmarks
} // namespace sha

BENCHMARK_MAIN();
