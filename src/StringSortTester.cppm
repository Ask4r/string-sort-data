module;

#include <chrono>
#include <concepts>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <string>
#include <type_traits>
#include <vector>

export module StringSortTester;

import StringGenerator;

static constexpr auto BENCH_MIN = std::size_t{100};
static constexpr auto BENCH_MAX = std::size_t{3000};
static constexpr auto BENCH_STEP = std::size_t{100};
static constexpr auto BENCH_REPS = std::size_t{3};

template <typename F, typename Ret, typename... Args>
concept invocable_ret = std::invocable<F, Args...> && std::convertible_to<std::invoke_result_t<F, Args...>, Ret>;

export namespace sort_test {

enum class GeneratorType {
    Random,
    ReverseSorted,
    NearlySorted,
};

struct BenchRes {
    std::size_t size = {};
    std::int64_t nanos = {};
    std::size_t ops = {};
};

class StringSortTester {
   private:
    using Iter = std::vector<std::string>::iterator;

    StringGenerator gen = StringGenerator(BENCH_MAX);
    GeneratorType gen_type = GeneratorType::Random;

    template <invocable_ret<std::size_t, Iter, Iter> Func>
    constexpr auto bench_once(std::vector<std::string>& v, Func&& func) const -> BenchRes {
        auto start = std::chrono::high_resolution_clock::now();
        auto ret = func(std::begin(v), std::end(v));
        auto elapsed = std::chrono::high_resolution_clock::now() - start;
        auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(elapsed).count();
        return {
            .size = std::size(v),
            .nanos = nanos,
            .ops = ret,
        };
    }

    constexpr auto generate(std::size_t s) -> std::vector<std::string> {
        switch (gen_type) {
            case GeneratorType::Random:
                return gen.generate_random(s);
            case GeneratorType::ReverseSorted:
                return gen.generate_reverse_sorted(s);
            case GeneratorType::NearlySorted:
                return gen.generate_nearly_sorted(s);
        }
        throw std::runtime_error("Unknown gen_type occured.");
    }

   public:
    constexpr StringSortTester() = default;

    constexpr auto prepare() -> void {
        gen.populate();
    }

    constexpr auto set_generator_type(GeneratorType gen_type_k) -> void {
        gen_type = gen_type_k;
    }

    template <invocable_ret<std::size_t, Iter, Iter> Func>
    constexpr auto bench(Func&& func) -> std::vector<BenchRes> {
        auto res = std::vector<BenchRes>{};
        res.reserve((BENCH_MAX - BENCH_MIN + 1) / BENCH_STEP);
        for (auto s = BENCH_MIN; s <= BENCH_MAX; s += BENCH_STEP) {
            auto mean_bench_res = BenchRes{};
            mean_bench_res.size = s;
            for (auto _ : std::views::iota(0uz, BENCH_REPS)) {
                auto v = generate(s);
                auto bench_res = bench_once(v, std::forward<Func>(func));
                mean_bench_res.nanos += bench_res.nanos;
                mean_bench_res.ops += bench_res.ops;
            }
            mean_bench_res.ops /= BENCH_REPS;
            mean_bench_res.nanos /= BENCH_REPS;
            res.emplace_back(mean_bench_res);
        }
        return res;
    }
};

};  // namespace sort_test
