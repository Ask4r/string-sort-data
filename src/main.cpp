#include <fstream>
#include <filesystem>
#include <iostream>

import StringSortTester;
import sort;

static constexpr auto Q_RES_F = "qsort.csv";
static constexpr auto M_RES_F = "msort.csv";
static constexpr auto R_RES_F = "rsort.csv";
static constexpr auto QR_RES_F = "qrsort.csv";

constexpr auto process_res(std::vector<sort_test::BenchRes>& res, std::filesystem::path fname) -> void {
    auto file = std::ofstream(fname);
    file << "size;nanos;ops\n";
    for (auto r : res) {
        file << r.size << ";" << r.nanos << ";" << r.ops << "\n";
    }
}

auto main() -> int {
    auto out_dir = std::filesystem::path{};
    std::cout << "Output dir:" << std::endl;
    std::cin >> out_dir;

    auto tester = sort_test::StringSortTester{};

    tester.prepare();

    // Uncomment required option. Default is Random.

    // tester.set_generator_type(sort_test::GeneratorType::Random);
    // tester.set_generator_type(sort_test::GeneratorType::ReverseSorted);
    // tester.set_generator_type(sort_test::GeneratorType::NearlySorted);

    auto q_res = tester.bench([](auto&& b, auto&& e) -> auto { return sort::ternary_string_quicksort(b, e); });
    auto m_res = tester.bench([](auto&& b, auto&& e) -> auto { return sort::string_merge_sort(b, e); });
    auto r_res = tester.bench([](auto&& b, auto&& e) -> auto { return sort::string_radix_sort(b, e); });
    auto rq_res = tester.bench([](auto&& b, auto&& e) -> auto { return sort::string_radix_quick_sort(b, e); });

    process_res(q_res, out_dir / Q_RES_F);
    process_res(m_res, out_dir / M_RES_F);
    process_res(r_res, out_dir / R_RES_F);
    process_res(rq_res, out_dir / QR_RES_F);

    return 0;
}
