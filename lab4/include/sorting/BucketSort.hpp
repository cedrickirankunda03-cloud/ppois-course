#ifndef BUCKET_SORT_HPP
#define BUCKET_SORT_HPP

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iterator>
#include <stdexcept>
#include <vector>

/**
 * @brief Extracts a numeric key from a numeric value.
 */
template <typename T>
struct IdentityKey {
    double operator()(const T& value) const {
        return static_cast<double>(value);
    }
};

/**
 * @brief Sorts values using the Bucket Sort algorithm.
 *
 * Supports numeric values and custom objects through a key extractor.
 */
template <typename RandomIt,
          typename KeyExtractor = IdentityKey<
              typename std::iterator_traits<RandomIt>::value_type>>
void bucketSort(RandomIt first, RandomIt last,
                std::size_t bucketCount = 10,
                KeyExtractor key = KeyExtractor()) {

    using Value = typename std::iterator_traits<RandomIt>::value_type;

    if (first == last) {
        return;
    }

    if (bucketCount == 0) {
        throw std::invalid_argument(
            "Bucket count must be greater than zero.");
    }

    std::vector<Value> values(first, last);

    double minimum = key(values.front());
    double maximum = minimum;

    for (const Value& value : values) {
        const double currentKey = key(value);

        if (!std::isfinite(currentKey)) {
            throw std::invalid_argument(
                "Bucket Sort requires finite numeric keys.");
        }

        minimum = std::min(minimum, currentKey);
        maximum = std::max(maximum, currentKey);
    }

    if (minimum == maximum) {
        std::stable_sort(values.begin(), values.end(),
            [&key](const Value& a, const Value& b) {
                return key(a) < key(b);
            });

        std::copy(values.begin(), values.end(), first);
        return;
    }

    std::vector<std::vector<Value>> buckets(bucketCount);

    for (const Value& value : values) {
        const double normalized =
            (key(value) - minimum) / (maximum - minimum);

        std::size_t index = static_cast<std::size_t>(
            normalized * static_cast<double>(bucketCount));

        if (index >= bucketCount) {
            index = bucketCount - 1;
        }

        buckets[index].push_back(value);
    }

    for (auto& bucket : buckets) {
        std::stable_sort(bucket.begin(), bucket.end(),
            [&key](const Value& a, const Value& b) {
                return key(a) < key(b);
            });
    }

    RandomIt output = first;

    for (const auto& bucket : buckets) {
        for (const Value& value : bucket) {
            *output = value;
            ++output;
        }
    }
}

#endif
