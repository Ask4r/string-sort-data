module;

#include <algorithm>
#include <random>
#include <ranges>
#include <string>

export module StringGenerator;

static constexpr auto SEED = std::size_t{0xA55'B00B5'69'420};

static constexpr auto CHARACTERS = std::string_view{
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-"};

export namespace sort_test {
using std::vector;

class StringGenerator {
   private:
    std::size_t max_size = 0;
    std::mt19937 gen = {};

    std::vector<std::string> random = {};
    std::vector<std::string> reverse_sorted = {};
    std::vector<std::string> nearly_sorted = {};

    constexpr auto generate_random_string() -> std::string {
        auto length_dist = std::uniform_int_distribution<std::size_t>(10, 200);
        auto char_dist = std::uniform_int_distribution<std::size_t>(0, std::size(CHARACTERS) - 1);

        auto length = length_dist(gen);
        auto str = std::string{};
        for (auto _ : std::views::iota(0uz, length)) {
            str += CHARACTERS[char_dist(gen)];
        }
        return str;
    }

    constexpr auto get_random_subvec(const std::vector<std::string>& vec, std::size_t size)
        -> std::vector<std::string> {
        auto start_dist = std::uniform_int_distribution<std::size_t>(0, max_size - size);
        auto start = start_dist(gen);
        return {std::begin(vec) + static_cast<std::ptrdiff_t>(start),
                std::begin(vec) + static_cast<std::ptrdiff_t>(start + size)};
    }

   public:
    constexpr explicit StringGenerator(std::size_t max_size) : gen(SEED), max_size(max_size) {
    }

    constexpr auto populate() -> void {
        random.resize(max_size);
        std::ranges::generate(random, [&]() -> std::string { return generate_random_string(); });

        reverse_sorted = random;
        std::ranges::sort(reverse_sorted, std::greater<std::string>());

        nearly_sorted = random;
        std::ranges::sort(nearly_sorted);
        auto swaps = max_size / 20;
        auto index_dist = std::uniform_int_distribution<std::size_t>(0, max_size - 1);
        for (auto _ : std::views::iota(0uz, swaps)) {
            std::swap(nearly_sorted.at(index_dist(gen)), nearly_sorted.at(index_dist(gen)));
        }
    }

    constexpr auto generate_random(std::size_t size) -> vector<std::string> {
        return get_random_subvec(random, size);
    }

    constexpr auto generate_reverse_sorted(std::size_t size) -> std::vector<std::string> {
        return get_random_subvec(reverse_sorted, size);
    }

    constexpr auto generate_nearly_sorted(std::size_t size) -> std::vector<std::string> {
        return get_random_subvec(nearly_sorted, size);
    }
};

};  // namespace sort_test
