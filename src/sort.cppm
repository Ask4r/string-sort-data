module;

#include <algorithm>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

export module sort;

using Iter = std::vector<std::string>::iterator;

// quicksort

constexpr auto tsq_rec(Iter begin, Iter end, std::size_t depth) -> std::size_t {
    static constexpr auto CH_NIL = static_cast<char>(-1);
    if (begin + 1 >= end) {
        return 0;
    }

    auto ops = std::size_t{0};

    auto pivot_str = *begin;
    auto pivot_char = (depth < std::size(pivot_str)) ? pivot_str.at(depth) : CH_NIL;

    auto lt = begin;
    auto gt = end - 1;
    auto it = std::next(begin);

    while (it <= gt) {
        char current_char = (depth < std::size(*it)) ? it->at(depth) : CH_NIL;

        if (current_char < pivot_char) {
            ops += 1;
            std::swap(*lt, *it);
            lt++;
            it++;
        } else if (current_char > pivot_char) {
            ops += 2;
            std::swap(*it, *gt);
            gt--;
        } else {
            ops += 2;
            it++;
        }
    }

    ops += tsq_rec(begin, lt, depth);
    ops += 1;
    if (pivot_char != CH_NIL) {
        ops += tsq_rec(lt, gt + 1, depth + 1);
    }
    ops += tsq_rec(gt + 1, end, depth);
    return ops;
}

// merge sort

struct LcpString {
    std::string str;
    std::size_t lcp;
};

using LcpIter = std::vector<LcpString>::iterator;

constexpr auto s_cmp(std::string_view s1, std::string_view s2, std::size_t& mathed, std::size_t& ops)
    -> std::ptrdiff_t {
    while (mathed < std::min(std::size(s1), std::size(s2))) {
        ops += 1;
        if (s1.at(mathed) < s2.at(mathed)) {
            return -1;
        }
        ops += 1;
        if (s1.at(mathed) > s2.at(mathed)) {
            return 1;
        }
        mathed++;
    }
    return 0;
}

constexpr auto lcp_merge(LcpIter begin, LcpIter mid, LcpIter end, std::size_t& ops) -> void {
    auto l = std::vector(std::make_move_iterator(begin), std::make_move_iterator(mid));
    auto r = std::vector(std::make_move_iterator(mid), std::make_move_iterator(end));

    auto it_l = std::begin(l);
    auto it_r = std::begin(r);
    auto it_k = begin;

    auto curr_lcp = std::size_t{0};

    while (it_l != std::end(l) && it_r != std::end(r)) {
        auto min_lcp = std::min(it_l->lcp, it_r->lcp);
        auto matched = min_lcp;

        if (s_cmp(it_l->str, it_r->str, matched, ops) < 0) {
            it_l->lcp = curr_lcp;
            *it_k = std::move(*it_l);
            curr_lcp = matched;
            it_l++;
        } else {
            it_r->lcp = curr_lcp;
            *it_k = std::move(*it_r);
            curr_lcp = matched;
            it_r++;
        }
        it_k++;
    }

    auto p_lcp = std::size_t{};
    while (it_l != std::end(l)) {
        p_lcp = it_l->lcp;
        it_l->lcp = curr_lcp;
        *it_k = std::move(*it_l);
        curr_lcp = p_lcp;
        it_l++;
        it_k++;
    }
    while (it_r != std::end(r)) {
        p_lcp = it_r->lcp;
        it_r->lcp = curr_lcp;
        *it_k = std::move(*it_r);
        curr_lcp = p_lcp;
        it_r++;
        it_k++;
    }
}

constexpr auto merge_sort_rec(LcpIter begin, LcpIter end, std::size_t& ops) -> void {
    if (begin == end || begin + 1 == end) {
        return;
    }
    auto mid = begin + std::distance(begin, end) / 2;
    merge_sort_rec(begin, mid, ops);
    merge_sort_rec(mid, end, ops);
    lcp_merge(begin, mid, end, ops);
}

// msb radix sort

static constexpr auto CHARS = std::size_t{256};

constexpr auto char_at(std::string_view s, std::size_t d) -> char {
    return d < std::size(s) ? s[d] : static_cast<char>(-1);
}

constexpr auto msd_sort(Iter begin, Iter end, std::size_t d, std::vector<std::string>& aux, std::size_t& ops) -> void {
    if (begin == end || begin + 1 == end) {
        return;
    }

    auto count = std::vector<std::ptrdiff_t>(CHARS + 2, 0);

    for (const auto& s : std::ranges::subrange(begin, end)) {
        ops += 1;
        count.at(char_at(s, d) + 2)++;
    }
    for (auto r : std::views::iota(0uz, CHARS + 1)) {
        count.at(r + 1) += count.at(r);
    }
    for (const auto& s : std::ranges::subrange(begin, end)) {
        ops += 1;
        auto& cnt = count.at(char_at(s, d) + 1);
        aux.at(cnt) = s;
        cnt++;
    }
    for (auto i : std::views::iota(0z, std::distance(begin, end))) {
        begin[i] = aux.at(i);
    }
    for (auto r : std::views::iota(0uz, CHARS)) {
        msd_sort(begin + count.at(r), begin + count.at(r + 1), d + 1, aux, ops);
    }
}

// msb radix quick sort

static constexpr auto QUICKSORT_THRESHOLD = std::size_t{74};

constexpr auto msd_sort_quick(Iter begin, Iter end, std::size_t d, std::vector<std::string>& aux, std::size_t& ops)
    -> void {
    if (begin == end || begin + 1 == end) {
        return;
    }

    auto count = std::vector<std::ptrdiff_t>(CHARS + 2, 0);

    for (const auto& s : std::ranges::subrange(begin, end)) {
        ops += 1;
        count.at(char_at(s, d) + 2)++;
    }
    for (auto r : std::views::iota(0uz, CHARS + 1)) {
        count.at(r + 1) += count.at(r);
    }
    for (const auto& s : std::ranges::subrange(begin, end)) {
        ops += 1;
        auto& cnt = count.at(char_at(s, d) + 1);
        aux.at(cnt) = s;
        cnt++;
    }
    for (auto i : std::views::iota(0z, std::distance(begin, end))) {
        begin[i] = aux.at(i);
    }
    for (auto r : std::views::iota(0uz, CHARS)) {
        if (count.at(r + 1) - count.at(r) <= QUICKSORT_THRESHOLD) {
            ops += tsq_rec(begin + count.at(r), begin + count.at(r + 1), 0);
        } else {
            msd_sort_quick(begin + count.at(r), begin + count.at(r + 1), d + 1, aux, ops);
        }
    }
}

export namespace sort {

// quicksort - 375875640

constexpr auto ternary_string_quicksort(Iter begin, Iter end) -> std::size_t {
    return tsq_rec(begin, end, 0);
}

// merge sort - 375942875

constexpr auto string_merge_sort(Iter begin, Iter end) -> std::size_t {
    auto ops = std::size_t{0};

    auto ps = std::vector<LcpString>{};
    ps.reserve(std::distance(begin, end));
    std::transform(std::make_move_iterator(begin), std::make_move_iterator(end), std::back_inserter(ps),
                   [](auto&& s) -> auto { return LcpString{.str = std::move(s), .lcp = 0}; });

    merge_sort_rec(std::begin(ps), std::end(ps), ops);

    std::transform(std::make_move_iterator(std::begin(ps)), std::make_move_iterator(std::end(ps)), begin,
                   [](auto&& p) -> auto { return std::move(p.str); });

    return ops;
}

// msb radix sort - 375952428

constexpr auto string_radix_sort(Iter begin, Iter end) -> std::size_t {
    auto ops = std::size_t{0};
    auto aux = std::vector<std::string>(std::distance(begin, end));
    msd_sort(begin, end, 0, aux, ops);
    return ops;
}

// msb radix quick sort - 375953069

constexpr auto string_radix_quick_sort(Iter begin, Iter end) -> std::size_t {
    auto ops = std::size_t{0};
    auto aux = std::vector<std::string>(std::distance(begin, end));
    msd_sort_quick(begin, end, 0, aux, ops);
    return ops;
}

};  // namespace sort
