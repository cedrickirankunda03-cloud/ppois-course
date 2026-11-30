#ifndef SELECTION_SORT_HPP
#define SELECTION_SORT_HPP

#include <functional>
#include <iterator>

template <typename RandomIt, typename Compare = std::less<>>
void selectionSort(RandomIt first, RandomIt last,
                   Compare compare = Compare()) {

    for (RandomIt current = first; current != last; ++current) {
        RandomIt smallest = current;

        for (RandomIt candidate = current + 1;
             candidate != last; ++candidate) {

            if (compare(*candidate, *smallest)) {
                smallest = candidate;
            }
        }

        if (smallest != current) {
            std::iter_swap(current, smallest);
        }
    }
}

#endif
